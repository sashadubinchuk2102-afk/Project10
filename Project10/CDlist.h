#pragma once
#include <iostream>
using std::cout;
using std::endl;

template <typename T>
class CDList
{
private:
    struct Node
    {
        T data;
        Node* next = nullptr;
        Node* prev = nullptr;
        Node(const T& d) : data(d) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    size_t count = 0;

public:
    CDList() = default;
    ~CDList() { clear(); }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }
    void push_front(const T& value)
    {
        Node* n = new Node(value);

        if (empty())
        {
            head = tail = n;
        }
        else
        {
            n->next = head;
            head->prev = n;
            head = n;
        }
        count++;
    }

    void push_back(const T& value)
    {
        Node* n = new Node(value);

        if (empty())
        {
            head = tail = n;
        }
        else
        {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
        count++;
    }

    void pop_front()
    {
        if (empty()) return;

        Node* t = head;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev = nullptr;
        }

        delete t;
        count--;
    }

    void pop_back()
    {
        if (empty()) return;

        Node* t = tail;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            tail->next = nullptr;
        }

        delete t;
        count--;
    }

    void clear()
    {
        while (!empty())
            pop_front();
    }

    bool remove(const T& value)
    {
        if (empty()) return false;
        Node* cur = head;

        while (cur)
        {
            if (cur->data == value)
            {
                if (cur == head)
                {
                    pop_front();
                    return true;
                }
                if (cur == tail)
                {
                    pop_back();
                    return true;
                }

                cur->prev->next = cur->next;
                cur->next->prev = cur->prev;

                delete cur;
                count--;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }
    void print_left() const
    {
        Node* cur = head;
        while (cur)
        {
            cout << cur->data << "\t";
            cur = cur->next;
        }
        cout << endl;
    }

    void print_right() const
    {
        Node* cur = tail;
        while (cur)
        {
            cout << cur->data << "\t";
            cur = cur->prev;
        }
        cout << endl;
    }

    bool insert_before(const T& beforeValue, const T& newValue)
    {
        Node* cur = head;

        while (cur)
        {
            if (cur->data == beforeValue)
            {
                if (cur == head)
                {
                    push_front(newValue);
                    return true;
                }

                Node* n = new Node(newValue);
                n->next = cur;
                n->prev = cur->prev;
                cur->prev->next = n;
                cur->prev = n;

                count++;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }
    bool insert_after(const T& afterValue, const T& newValue)
    {
        Node* cur = head;

        while (cur)
        {
            if (cur->data == afterValue)
            {
                if (cur == tail)
                {
                    push_back(newValue);
                    return true;
                }

                Node* n = new Node(newValue);
                n->prev = cur;
                n->next = cur->next;

                cur->next->prev = n;
                cur->next = n;

                count++;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }
    int replace(const T& oldValue, const T& newValue)
    {
        int replaced = 0;
        Node* cur = head;

        while (cur)
        {
            if (cur->data == oldValue)
            {
                cur->data = newValue;
                replaced++;
            }
            cur = cur->next;
        }

        return replaced;
    }
    void reverse()
    {
        if (count < 2) return;

        Node* cur = head;
        Node* tmp = nullptr;

        while (cur)
        {
            tmp = cur->prev;
            cur->prev = cur->next;
            cur->next = tmp;
            cur = cur->prev;
        }

        tmp = head;
        head = tail;
        tail = tmp;
    }

    CDList operator+(const CDList& other) const
    {
        CDList result;

        for (Node* cur = head; cur; cur = cur->next)
            result.push_back(cur->data);

        for (Node* cur = other.head; cur; cur = cur->next)
            result.push_back(cur->data);

        return result;
    }

    CDList operator*(const CDList& other) const
    {
        CDList result;

        for (Node* a = head; a; a = a->next)
        {
            bool exists = false;
            for (Node* r = result.head; r; r = r->next)
                if (r->data == a->data)
                    exists = true;

            if (exists) continue;

            for (Node* b = other.head; b; b = b->next)
            {
                if (a->data == b->data)
                {
                    result.push_back(a->data);
                    break;
                }
            }
        }

        return result;
    }
};

