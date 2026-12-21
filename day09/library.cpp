#include <iostream>
#include <string>
#include <map>
#include <unordered_set>
#include <unordered_map>

struct Book
{
  int id;
  std::string title;
  std::string author;
};

class Library
{
public:
  void add(const Book &book)
  {
    // TODO 1:
    books_[book.id] = book;
  }

  const Book *find(int id) const
  {
    // TODO 2 : return a pointer to the book or nullptr if not found
    auto it = books_.find(id);

    if (it == books_.end())
    {
      return nullptr;
    }
    return &it->second;
  }

  bool borrow(int id)
  {
    // TODO 3: false if no such book . or already borrowed ,else mark it and return true
    if (books_.count(id) == 0)
    {
      return false;
    }
    if (borrowed_.count(id) != 0)
    {
      return false;
    }
    borrowed_.insert(id);
    return true;
  }

  void print_sorted() const
  {
    // TODO 4: print every book sorted by title
    std::map<std::string, int> sorted;

    // Put title -> ID into the map
    for (const auto &[id, book] : books_)
    {
      sorted[book.title] = id;
    }

    // Print in alphabetical order
    for (const auto &[title, id] : sorted)
    {

      const Book *book = find(id);

      std::cout << "ID: " << book->id
                << " | Title: " << book->title
                << " | Author: " << book->author
                << '\n';
    }
  }

private:
  std::unordered_map<int, Book> books_; // ID-> Book : fast Lookup
  std::unordered_set<int> borrowed_;    // IDs currently borrowed
};

int main() {

    Library library;

    // Add books
    library.add({101, "Clean Code", "Robert Martin"});
    library.add({102, "The Pragmatic Programmer", "Andrew Hunt"});
    library.add({103, "Atomic Habits", "James Clear"});

    // Find a book
    const Book* book = library.find(101);

    if (book != nullptr) {
        std::cout << "Found: " << book->title << '\n';
    } else {
        std::cout << "Book not found\n";
    }

    if (library.find(999) == nullptr) {
    std::cout << "Book 999 not found\n";
   }

    // Borrow a book
    std::cout << "\nBorrowing books:\n";

    std::cout << std::boolalpha;

    std::cout << "Borrow 101: "
              << library.borrow(101) << '\n';

    std::cout << "Borrow 101 again: "
              << library.borrow(101) << '\n';

    std::cout << "Borrow 999: "
              << library.borrow(999) << '\n';

    // Print sorted books
    std::cout << "\nBooks sorted by title:\n";

    library.print_sorted();

    return 0;
}