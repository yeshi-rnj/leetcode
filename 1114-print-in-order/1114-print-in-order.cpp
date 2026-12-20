#include <mutex>
#include <condition_variable>
#include <functional>
using namespace std;

class Foo {
    mutex m;
    condition_variable cv;
    int turn = 1;   // which method is allowed to run next

public:
    Foo() {}

    void first(function<void()> printFirst) {
        unique_lock<mutex> lock(m);
        // turn is already 1, so no waiting needed
        printFirst();
        turn = 2;
        cv.notify_all();
    }

    void second(function<void()> printSecond) {
        unique_lock<mutex> lock(m);
        cv.wait(lock, [this] { return turn == 2; });
        printSecond();
        turn = 3;
        cv.notify_all();
    }

    void third(function<void()> printThird) {
        unique_lock<mutex> lock(m);
        cv.wait(lock, [this] { return turn == 3; });
        printThird();
    }
};