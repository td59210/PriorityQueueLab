#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <stdexcept>

using namespace std;

template <typename T>
class PriorityQueue {
private:
    vector<T> data;
    function<double(T)> priorityFunc;

public:

    PriorityQueue(function<double(T)> func) {
        priorityFunc = func;
    }

    void push(T value) {
        data.push_back(value);

        sort(data.begin(), data.end(),
            [this](T a, T b) {
                return priorityFunc(a) > priorityFunc(b);
            });
    }

    T pop() {
        if (data.empty()) {
            throw out_of_range("Cannot pop from empty priority queue!");
        }

        T value = data.front();  //highest priority
        data.erase(data.begin());  
        return value;
    }

    bool empty() const {
        return data.empty();
    }
};

int main() {

    PriorityQueue<int> pq([](int x) {
        return (double)x;
        });

    pq.push(5);
    pq.push(1);
    pq.push(10);
    pq.push(3);

    cout << "Priority order:" << endl;

    while (!pq.empty()) {
        cout << pq.pop() << endl;
    }

    return 0;
}