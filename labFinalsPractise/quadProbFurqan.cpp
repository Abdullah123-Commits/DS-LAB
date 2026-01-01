#include <iostream>
#include <string>
using namespace std;

class HashTable
{
private:
    int *table;
    int size;
    int cap;

    static const int EMPTY = -1;
    static const int TOMBSTONE = -2;

    int hashFunc(int key)
    {
        return key % cap;
    }

    bool isPrime(int n)
    {
        if (n < 2)
            return false;

        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                return false;
        }
        return true;
    }
    int nextPrime(int n)
    {
        while (!isPrime(n))
            n++;
        return n;
    }

    void rehash()
    {
        int oldCap = cap;
        int *oldTable = table;

        cap = nextPrime(cap * 2);
        table = new int[cap];
        size = 0;

        for (int i = 0; i < cap; i++)
        {
            table[i] = EMPTY;
        }

        for (int i = 0; i < oldCap; i++)
        {
            if (oldTable[i] >= 0)
            {
                insert(oldTable[i]);
            }
        }
        delete[] oldTable;
    }

public:
    HashTable(int c = 11) : cap(c), size(0)
    {
        table = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            table[i] = EMPTY;
        }
    }
    ~HashTable()
    {
        delete[] table;
    }

    void insert(int key)
    {
        double lf = (double)(size + 1) / cap;
        if (lf > 0.7)
        {
            rehash();
        }

        int index = hashFunc(key);

        for (int i = 0; i < cap; i++)
        {
            int newIndex = (index + (i * i)) % cap;

            if (table[newIndex] == EMPTY)
            {
                table[newIndex] = key;
                size++;
                return;
            }
        }
        cout << "INSERT FAILED!!" << endl;
    }

    int search(int val)
    {
        int index = hashFunc(val);

        for (int i = 0; i < cap; i++)
        {
            int newIndex = (index + (i * i)) % cap;

            if (table[newIndex] == val)
            {
                return newIndex;
            }
        }
        return -1;
    }

    void remove(int val)
    {
        int pos = search(val);
        if (pos != EMPTY)
        {
            table[pos] = EMPTY;
            size--;
        }
    }

    void display()
    {
        for (int i = 0; i < cap; i++)
        {
            cout << i << ": ";
            if (table[i] == EMPTY)
            {
                cout << "EMPTY";
            }
            else
                cout << table[i];
            cout << endl;
        }
    }
};

int main()
{
    HashTable ht;

    ht.insert(10);
    ht.insert(143);
    ht.insert(14);
    ht.insert(143);
    ht.insert(643);
    ht.insert(32);
    ht.insert(45);
    ht.insert(456);
    ht.insert(18);
    ht.insert(12);
    ht.insert(450);
    ht.insert(540);
    ht.insert(150);
    ht.insert(890);
    ht.insert(560);
    ht.insert(709);

    ht.display();

    return 0;
}