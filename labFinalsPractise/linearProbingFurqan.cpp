#include <iostream>
#include <string>
using namespace std;


class HashTable
{
private:
    int *table;
    int cap;
    int size;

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
            table[i] = -1;
        }
        for (int i = 0; i < oldCap; i++)
        {
            if (oldTable[i] != -1)
                insert(oldTable[i]);
        }
        delete[] oldTable;
    }

public:
    HashTable(int c = 11)
    {
        cap = c;
        size = 0;
        table = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            table[i] = -1;
        }
    }
    ~HashTable()
    {
        delete[] table;
    }

    void insert(int val)
    {
        double lf = (double)(size + 1) / cap;

        if (lf > 0.7)
        {
            rehash();
        }

        int index = hashFunc(val);
        while (table[index] != -1)
        {
            index = (index + 1) % cap;      // linear
        }
        table[index] = val;
        size++;
    }

    void display()
    {
        for (int i = 0; i < cap; i++)
        {
            cout << i << ":  ";
            if (table[i] == -1)
            {
                cout << "empty";
            }
            else
            {
                cout << table[i];
            }
            cout << endl;
        }
    }

    bool search(int val)
    {
        for (int i = 0; i < cap; i++)
        {
            if (table[i] == val)
            {
                return true;
            }
        }
        return false;
    }

    void remove(int val)
    {
        for (int i = 0; i < cap; i++)
        {
            if (table[i] == val)
            {
                table[i] = -1;
            }
        }
    }

    bool contains(int val)
    {
        return search(val);
    }

    void getLoadFactor()
    {
        float lf = (double)(size + 1) / cap;
        cout << "Load Factor: " << lf << endl;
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

    ht.remove(150);

    ht.display();

    cout << endl;

    ht.getLoadFactor();

    return 0;
}