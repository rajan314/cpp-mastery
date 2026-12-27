#include<iostream>
#include<queue>
#include<mutex>
#include<condition_variable>
#include<thread>

template <typename T>
class ThreadSafeQueue {
  private:
    std::queue<T> q;
    std::mutex m;
    std::condition_variable cv;
  
  public:
    void push( T value){
      {
        std::lock_guard<std::mutex> lock(m);
        q.push(std::move(value));
      }
      cv.notify_one();
    } 
    T pop(){
      std::unique_lock<std::mutex> lock(m);
      cv.wait(lock, [this]{
        return !q.empty();
      });
      T value = std::move(q.front());
      q.pop();
      return value;
    } 
};

int main(){
  ThreadSafeQueue<int> q;
  std::jthread consumer ([&q]{
    while(true){
      int x = q.pop();
      if(x == -1){
        break;
      }
      std::cout<<"consumed " << x << '\n';
    }
  });
  std::jthread producer([&q]{
    for(int i = 1; i<=10 ;++i ){
      q.push(i);
    }
    q.push(-1);
  });
}