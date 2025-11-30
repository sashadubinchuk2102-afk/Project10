#include <iostream>
#include "CDList.h"
using namespace std;

template<typename T>
void printTest(const string& text, const CDList<T>& list)
{
    cout << text << endl;
    cout << "Left  : "; list.print_left();
    cout << "Right : "; list.print_right();
    cout << "---------------------------" << endl;
}

int main()
{
    CDList<int> list;

    cout << "TEST: push_front / push_back" << endl;
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    list.push_back(4);
    list.push_back(5);
    printTest("After push_front & push_back:", list);

    cout << "TEST: pop_front / pop_back" << endl;
    list.pop_front();
    list.pop_back();
    printTest("After pop_front & pop_back:", list);

    cout << "TEST: insert_before" << endl;
    list.insert_before(3, 99);
    printTest("Insert 99 before 3:", list);

    cout << "TEST: insert_after" << endl;
    list.insert_after(4, 77);
    printTest("Insert 77 after 4:", list);

    cout << "TEST: replace" << endl;
    int replaced = list.replace(2, 111);
    cout << "Replaced count: " << replaced << endl;
    printTest("After replace 2 -> 111:", list);

    cout << "TEST: remove by value" << endl;
    list.remove(111);
    printTest("After remove 111:", list);

    cout << " TEST: reverse " << endl;
    list.reverse();
    printTest("After reverse:", list);

    cout << " TEST: operator+ (concat) " << endl;
    CDList<int> list2;
    list2.push_back(10);
    list2.push_back(20);
    list2.push_back(30);

    CDList<int> merged = list + list2;
    printTest("Merged list = list + list2:", merged);

    cout << " TEST: operator* (intersection) " << endl;
    CDList<int> list3;
    list3.push_back(3);
    list3.push_back(4);
    list3.push_back(20);
    list3.push_back(99);

    CDList<int> inter = merged * list3;
    printTest("Intersection (merged * list3):", inter);

    cout << "TEST: clear" << endl;
    list.clear();
    list2.clear();
    list3.clear();
    printTest("After clear() all lists:", list);
}

