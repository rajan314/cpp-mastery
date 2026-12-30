# Day 19: Key-Value Store design

Design of the mini Key-Value Store (`kvstore`), done on paper before writing any code.
Each section shows a diagram and explains **why** and **how**.

> The diagrams use [Mermaid](https://mermaid.js.org/). GitHub draws them automatically.
> In VS Code, install the **"Markdown Preview Mermaid Support"** extension, then open the preview (`Ctrl+Shift+V`).

---

## 1. What we are building

```text
$ ./kvstore
> SET AAPL 189.5        -> OK
> SET qty 100           -> OK
> GET AAPL              -> 189.5
> GET MSFT              -> (nil)
> DEL qty               -> 1
> KEYS                  -> AAPL
> SAVE                  -> OK
> EXIT
$ ./kvstore             <- next day
> GET AAPL              -> 189.5   (loaded from data.db)
```

`SET` / `GET` / `DEL` are **not C++**. They are command names we chose (copied from Redis). Inside, each one is C++ I already know:

| User types | Program calls | Inside the Store |
|---|---|---|
| `SET AAPL 189.5` | `store.set("AAPL", 189.5)` | `data_["AAPL"] = 189.5` (unordered_map) |
| `GET AAPL` | `store.get("AAPL")` → `std::optional<Value>` | `data_.find("AAPL")` (never `[]`) |

---

## 2. Step 1: Requirements

| MUST | Reply |
|---|---|
| `SET key value` | `OK` |
| `GET key` | the value, or `(nil)` if missing |
| `DEL key` | `1` if deleted, `0` if it did not exist |
| `KEYS` | all keys, sorted, one per line |
| `SAVE` | `OK` after writing to disk |
| `EXIT` | saves, then quits |
| Values | `long long`, `double` or `string` (auto-detected: `100`, `189.5`, `hello`) |
| Persistence | load at start; save on `SAVE`, `EXIT`, and auto-save every 5 s |
| Bad input | `ERR <reason>`, and **keep running** |
| Crash during save | old file stays safe (temp file + rename) |

**WON'T (this version):** networking, users/passwords, GUI, expiring keys.

- **Why a WON'T list:** each of those is a project of its own. Without the list, the project never finishes.
- **Why exact replies:** a vague requirement becomes a bug later ("what does `DEL` print if the key is missing?").

---

## 3. Step 2: Component diagram

```mermaid
flowchart TD
    U([User]) -->|"SET AAPL 189.5"| R[REPL loop - main<br/>read, run, print, repeat]
    R -->|text line| P[Parser<br/>turns text into a Command]
    P -->|"unique_ptr#lt;Command#gt;"| C[Command<br/>does ONE action]
    C -->|set / get / del| S[Store<br/>data in memory + mutex]
    S -->|snapshot| ST[Storage<br/>the ONLY part touching the file]
    ST -->|data.tmp, then rename| DB[(data.db<br/>file on disk)]
    A[Auto-save thread<br/>every 5 seconds] -->|"1. snapshot()"| S
    A -->|"2. save(snapshot)"| ST

    classDef ext fill:#F1F1EE,stroke:#878787,color:#444444
    classDef ours fill:#EEEDFE,stroke:#534AB7,color:#3C3489
    classDef thread fill:#E1F5EE,stroke:#0F6E56,color:#085041
    classDef file fill:#FAEEDA,stroke:#BA7517,color:#633806
    class U ext
    class R,P,C,S,ST ours
    class A thread
    class DB file
```

At **start-up only**, the data flows up once: `main` → `storage.load()` → `store.load(data)`.

**Why each box has one job (separation of concerns):**
- The **Parser never touches the Store**. Its only job is understanding text, so it can be tested with strings alone: does `parse("SET a 1")` give a `SetCommand`? Does `parse("HELLO")` throw?
- If the Parser also changed the Store, every parser test would need a store, and a bug in one would look like a bug in the other.
- **Only Storage touches the file**: one place to make saving crash-safe, and one place to change the format.
- Interview line: *one job per component = easy to test, easy to change, easy to find bugs.*

---

## 4. Step 3: Sequence diagram of `GET AAPL`

```mermaid
sequenceDiagram
    actor User
    participant REPL
    participant Parser
    participant Cmd as GetCommand
    participant Store
    User->>REPL: "GET AAPL"
    REPL->>Parser: parse("GET AAPL")
    Note right of Parser: split words: GET | AAPL<br/>create GetCommand("AAPL")
    Parser-->>REPL: unique_ptr#lt;Command#gt;
    REPL->>Cmd: cmd->execute(store)
    Cmd->>Store: get("AAPL")
    Note right of Store: lock m_<br/>data_.find("AAPL")
    Store-->>Cmd: optional#lt;Value#gt;
    Cmd-->>REPL: "189.5"
    REPL-->>User: prints 189.5
```

**"What if" questions (a senior always asks these):**

| What if | Who notices | What the user sees |
|---|---|---|
| key `AAPL` missing | Store | `get` returns `std::nullopt` → `(nil)` |
| `GET` with no key | Parser | throws `ParseError` → `ERR GET needs a key`; the loop catches it and keeps running |
| `HELLO 123` | Parser | `ERR unknown command 'HELLO'` |

- **Why `find` and never `data_["AAPL"]` in `get()`:** `[]` **inserts** an empty value when the key is missing, so a GET would create keys. Also, `get()` is `const`, and `[]` is not allowed on a const map, so it would not even compile.
- **Why `optional` for a missing key:** a missing key is **normal**, not an error. "Nothing" is part of the type.

---

## 5. Step 4: Classes and ownership

```mermaid
classDiagram
    class Store {
        -unordered_map~string, Value~ data_
        -mutable mutex m_
        +set(key, value)
        +get(key) optional~Value~
        +del(key) bool
        +keys() vector~string~
        +snapshot() map copy
        +load(map)
    }
    class Storage {
        -string path_
        -mutex m_
        +save(map)
        +load() map
    }
    class Command {
        <<abstract>>
        +execute(Store&) string*
        +virtual destructor()
    }
    class Parser {
        +parse(string_view) unique_ptr~Command~
    }
    class SetCommand {
        -string key
        -Value value
    }
    class GetCommand {
        -string key
    }
    class DelCommand {
        -string key
    }
    class KeysCommand
    class SaveCommand {
        -Storage& storage_
    }

    Command <|-- SetCommand
    Command <|-- GetCommand
    Command <|-- DelCommand
    Command <|-- KeysCommand
    Command <|-- SaveCommand
    Parser ..> Command : creates
    Command ..> Store : uses Store&
    SaveCommand ..> Storage : uses Storage&
```

`main` **owns** `Store store;`, `Storage storage("data.db");` and the auto-save `std::jthread`, as plain objects on the stack.

```cpp
using Value = std::variant<long long, double, std::string>;

class Store {
public:
    void set(const std::string& key, Value value);
    std::optional<Value> get(const std::string& key) const;
    bool del(const std::string& key);                         // true = existed
    std::vector<std::string> keys() const;                    // sorted
    std::unordered_map<std::string, Value> snapshot() const;  // copy, for saving
    void load(std::unordered_map<std::string, Value> data);   // start-up
private:
    mutable std::mutex m_;                                     // protects data_
    std::unordered_map<std::string, Value> data_;
};

class Command {
public:
    virtual ~Command() = default;                              // MUST be virtual
    virtual std::string execute(Store& store) = 0;
};

std::unique_ptr<Command> parse(std::string_view line);        // throws ParseError

class Storage {
public:
    explicit Storage(std::string path);
    void save(const std::unordered_map<std::string, Value>& data);
    std::unordered_map<std::string, Value> load() const;
private:
    std::string path_;
    std::mutex m_;                                             // one save at a time
};
```

### Every decision: why and how

| Decision | Why | How |
|---|---|---|
| `unordered_map`, not `map` | O(1) average vs O(log n); only `KEYS` needs order | sort the result inside `keys()` |
| `Value = variant` | a value is exactly ONE of three types; the type says so | `std::variant<long long, double, std::string>` |
| `get` → `optional<Value>` | a missing key is normal, not an error | `return std::nullopt;` when `find()` fails |
| `del` → `bool` | the command prints `1` or `0` | `return data_.erase(key) == 1;` |
| `mutable std::mutex` | `get()` and `keys()` are `const` but must still lock | `mutable` lets const functions lock it |
| `Command` is abstract | one interface, many actions | `virtual std::string execute(Store&) = 0;` |
| `virtual ~Command()` | commands are deleted through a base pointer | `virtual ~Command() = default;` |
| `parse` → `unique_ptr<Command>` | the **text** decides the class at run time; abstract, so no slicing | `return std::make_unique<SetCommand>(key, value);` |
| `Store`, `Storage` by value in `main` | main owns them; stack + RAII = destroyed automatically | `Store store; Storage storage("data.db");` |
| `SaveCommand` holds `Storage&` | it only **uses** storage; main is the single owner | the constructor takes `Storage&` and keeps it |

### Ownership rules
- **Owner** = holds the object by value or `unique_ptr`. **User** = holds a reference.
- `SaveCommand` holds `Storage&`. A copy would be a second writer to the same file; a `unique_ptr` would destroy the storage after every `SAVE`.
- The reference is safe because a command lives for one loop step, while `storage` lives for all of `main`. **A reference must never outlive its object.**
- **Why `virtual ~Command`:** `unique_ptr<Command>` deletes through the base pointer. Without a virtual destructor, only `~Command` runs and the derived part (its `std::string key`) is never destroyed: undefined behaviour / a leak.

---

## 6. Error policy

| Situation | Normal or unusual? | How |
|---|---|---|
| `GET` of a missing key | normal | `optional` → `(nil)` |
| `SETT x 1` (typo) | user mistake | `parse` throws `ParseError`; the loop catches it, prints `ERR ...`, continues |
| corrupt `data.db` | unusual | `load()` throws; print the error and **stop** before overwriting anything |

```cpp
while (std::getline(std::cin, line)) {
    try {
        auto cmd = kv::parse(line);
        std::cout << cmd->execute(store) << '\n';
    } catch (const kv::ParseError& e) {
        std::cout << "ERR " << e.what() << '\n';   // keep running
    }
}
```

**Why stop on a corrupt file:** if we started with an empty store, the next auto-save would **overwrite** the user's real data with nothing.

---

## 7. Step 5: File format

```text
KVSTORE 1             <- header: format name + version
i qty 100             <- type  key  value      i = long long
d AAPL 189.5          <-                       d = double
s name Rajan Singh    <-                       s = string (rest of the line)
```

| Question | Answer (why) |
|---|---|
| How does `load()` know `100` is a long long? | In memory it's a `variant`, but on disk it's only text, so we write a **type tag** letter |
| Where does `Rajan Singh` end? | Keys have no spaces, so the value is everything after the second space |
| Is this file really ours? | The **header** `KVSTORE 1`: wrong or missing → throw a clear error. The version lets the format change later |
| A bad line? | Throw with the line number: `data.db line 3: unknown type 'x'` |

- **Why plain text:** I can open `data.db` and read it while debugging.
- **Rules:** keys have no spaces; values have no newlines.

---

## 8. Step 5: Crash-safe save

```mermaid
flowchart LR
    A["1. snapshot<br/>copy map under the lock"] --> B["2. write<br/>to data.tmp"]
    B --> C["3. flush + close<br/>bytes reach the disk"]
    C --> D["4. rename<br/>data.tmp -> data.db"]
    B -. "crash here" .-> X["data.db = OLD, complete<br/>data.tmp = half written (ignored)"]
    D --> Y["data.db = NEW, complete"]

    classDef step fill:#E6F1FB,stroke:#185FA5,color:#0C447C
    classDef snap fill:#EEEDFE,stroke:#534AB7,color:#3C3489
    classDef good fill:#EAF3DE,stroke:#3B6D11,color:#27500A
    classDef bad fill:#FCEBEB,stroke:#A32D2D,color:#791F1F
    class A snap
    class B,C step
    class D,Y good
    class X bad
```

- **Crash at any point before step 4:** `data.db` is still the old, complete file. We lose only the last few seconds, never everything.
- **Rename is one atomic step**, so `data.db` is never half old, half new.

```cpp
void Storage::save(const Map& data) {
    std::lock_guard<std::mutex> lock(m_);       // one save at a time
    std::string tmp = path_ + ".tmp";
    {
        std::ofstream out(tmp);                 // RAII: closes itself
        out << "KVSTORE 1\n";
        for (const auto& [key, value] : data) { /* write one line */ }
        out.flush();
        if (!out) throw std::runtime_error("write failed: " + tmp);
    }                                           // closed here
    std::filesystem::rename(tmp, path_);        // atomic swap
}
```

---

## 9. Step 6: Threading (the shop story)

| Story | Program |
|---|---|
| notebook | the Store (all keys and values) |
| shopkeeper | MAIN thread: serves `SET` / `GET` all day |
| accountant | AUTO-SAVE thread: every 5 s photocopies the notebook and files it in the cabinet |
| cabinet | the disk (`data.db`) |
| notebook key / cabinet key | `Store::m_` / `Storage::m_` |

```mermaid
flowchart LR
    subgraph MAIN["MAIN thread"]
        direction TB
        M1[read a line] --> M2[parse -> command] --> M3["execute(store)"] --> M4[print the reply]
    end
    subgraph AUTO["AUTO-SAVE thread"]
        direction TB
        A1["wait 5 s (or stop)"] --> A2["snap = snapshot()"] --> A3["save(snap)"] --> A4[loop again]
    end
    S["Store<br/>lock: Store::m_"]
    ST["Storage<br/>lock: Storage::m_"]
    M3 --> S
    A2 --> S
    A3 --> ST

    classDef main fill:#EEEDFE,stroke:#534AB7,color:#3C3489
    classDef auto fill:#E1F5EE,stroke:#0F6E56,color:#085041
    classDef shared fill:#FAEEDA,stroke:#BA7517,color:#633806
    class M1,M2,M3,M4 main
    class A1,A2,A3,A4 auto
    class S,ST shared
```

| Question | Answer |
|---|---|
| How many threads? | 2: main (commands) + auto-save (every 5 s) |
| What is shared? | the Store's `data_` map |
| Which lock? | `Store::m_`. **Every** Store function locks it, reads too |
| Why lock only for the copy? | copying = microseconds; writing the file = milliseconds. Holding the lock during the disk write would block every command |
| `SAVE` + auto-save together? | both write `data.tmp` → mixed, garbage file. Fix: a **second** mutex, `Storage::m_` |
| Stop at `EXIT`? | `jthread` `request_stop()` = a tap on the shoulder. The thread waits up to 5 s **or** wakes at once on a stop request; the jthread destructor requests stop and joins |

**Three rules:**
1. Shared data → **one mutex**, taken by **every** function that touches it.
2. Hold a lock **as briefly as possible**: copy under the lock, do slow work (disk) outside it.
3. Two different things to protect (map and file) → **two mutexes**. Always take them in the same order (Store, then Storage), so threads cannot deadlock.

---

## 10. Project layout and plan

```text
kvstore/
  CMakeLists.txt          one library (kvcore) shared by app + tests
  include/kv/             value.h  store.h  command.h  parser.h  storage.h
  src/                    store.cpp  parser.cpp  command.cpp  storage.cpp  main.cpp
  tests/                  test_store.cpp  test_parser.cpp  test_storage.cpp
  bench/                  bench_store.cpp
  README.md
```

| Day | Goal |
|---|---|
| 20 | repo + CMake skeleton, Store + its tests |
| 21 | Parser + commands + REPL |
| 22 | save / load / errors |
| 23 | concurrency: auto-save thread, multi-thread test under TSan |
| 24 | finish: tests, ASan + TSan, benchmark, README, review |

**Why one library (`add_library(kvcore ...)`):** the app and the tests need the **same** store code. Compile it once, link it twice.