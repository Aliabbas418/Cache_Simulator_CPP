#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <climits>

using namespace std;

struct CacheLine
{
bool valid;
unsigned long long tag;
int lastUsed;
int insertedTime;


CacheLine()
{
    valid = false;
    tag = 0;
    lastUsed = 0;
    insertedTime = 0;
}


};

bool isPowerOfTwo(int number)
{
return number > 0 &&
(number & (number - 1)) == 0;
}

int main()
{
int cacheSize;
int blockSize;
int associativity;
int policy;


int hits = 0;
int misses = 0;
int evictions = 0;
int totalAccesses = 0;
int currentTime = 0;

cout << "============================\n";
cout << "      CACHE SIMULATOR\n";
cout << "============================\n";

cout << "Enter Cache Size: ";
cin >> cacheSize;

cout << "Enter Block Size: ";
cin >> blockSize;

cout << "Enter Associativity: ";
cin >> associativity;

if (!isPowerOfTwo(cacheSize) ||
    !isPowerOfTwo(blockSize) ||
    !isPowerOfTwo(associativity))
{
    cout << "Error: Values must be powers of 2.\n";
    return 0;
}

int totalLines = cacheSize / blockSize;

if (associativity > totalLines)
{
    cout << "Error: Associativity is too large.\n";
    return 0;
}

int numberOfSets =
    totalLines / associativity;

cout << "\nReplacement Policy\n";
cout << "1. LRU\n";
cout << "2. FIFO\n";
cout << "3. Random\n";
cout << "Select: ";
cin >> policy;

if (policy < 1 || policy > 3)
{
    cout << "Invalid policy.\n";
    return 0;
}

vector<vector<CacheLine>> cache(
    numberOfSets,
    vector<CacheLine>(associativity)
);

srand(static_cast<unsigned int>(
    ::time(nullptr)
));

cout << "\nEnter memory accesses:\n";
cout << "Example: R 0x1000\n";
cout << "Enter Q to stop.\n";

while (true)
{
    char operation;

    cout << "\nEnter access: ";
    cin >> operation;

    if (operation == 'Q' ||
        operation == 'q')
    {
        break;
    }

    if (operation != 'R' &&
        operation != 'r' &&
        operation != 'W' &&
        operation != 'w')
    {
        cout << "Invalid operation.\n";
        continue;
    }

    string addressText;
    cin >> addressText;

    if (addressText.size() >= 2 &&
        addressText[0] == '0' &&
        (addressText[1] == 'x' ||
         addressText[1] == 'X'))
    {
        addressText =
            addressText.substr(2);
    }

    unsigned long long address = 0;

    stringstream converter;

    converter << hex
              << addressText;

    converter >> address;

    if (converter.fail())
    {
        cout << "Invalid address.\n";
        continue;
    }

    totalAccesses++;
    currentTime++;

    unsigned long long blockAddress =
        address / blockSize;

    int setIndex =
        blockAddress % numberOfSets;

    unsigned long long tag =
        blockAddress / numberOfSets;

    bool hit = false;
    int selectedWay = -1;

    for (int way = 0;
         way < associativity;
         way++)
    {
        if (cache[setIndex][way].valid &&
            cache[setIndex][way].tag == tag)
        {
            hit = true;
            selectedWay = way;
            break;
        }
    }

    if (hit)
    {
        hits++;

        if (policy == 1)
        {
            cache[setIndex][selectedWay]
                .lastUsed = currentTime;
        }

        cout << "HIT\n";
        cout << "Set: "
             << setIndex
             << "\n";

        cout << "Way: "
             << selectedWay
             << "\n";
    }
    else
    {
        misses++;

        for (int way = 0;
             way < associativity;
             way++)
        {
            if (!cache[setIndex][way].valid)
            {
                selectedWay = way;
                break;
            }
        }

        bool eviction = false;

        if (selectedWay == -1)
        {
            eviction = true;
            evictions++;

            if (policy == 3)
            {
                selectedWay =
                    rand() % associativity;
            }
            else if (policy == 1)
            {
                int minimumTime =
                    INT_MAX;

                for (int way = 0;
                     way < associativity;
                     way++)
                {
                    if (
                        cache[setIndex][way]
                            .lastUsed
                        <
                        minimumTime
                    )
                    {
                        minimumTime =
                            cache[setIndex][way]
                                .lastUsed;

                        selectedWay = way;
                    }
                }
            }
            else
            {
                int minimumTime =
                    INT_MAX;

                for (int way = 0;
                     way < associativity;
                     way++)
                {
                    if (
                        cache[setIndex][way]
                            .insertedTime
                        <
                        minimumTime
                    )
                    {
                        minimumTime =
                            cache[setIndex][way]
                                .insertedTime;

                        selectedWay = way;
                    }
                }
            }
        }

        cache[setIndex][selectedWay]
            .valid = true;

        cache[setIndex][selectedWay]
            .tag = tag;

        cache[setIndex][selectedWay]
            .lastUsed = currentTime;

        cache[setIndex][selectedWay]
            .insertedTime =
                currentTime;

        cout << "MISS\n";

        cout << "Set: "
             << setIndex
             << "\n";

        cout << "Way: "
             << selectedWay
             << "\n";

        if (eviction)
        {
            cout << "Eviction: YES\n";
        }
        else
        {
            cout << "Eviction: NO\n";
        }
    }
}

cout << "\n============================\n";
cout << "     FINAL STATISTICS\n";
cout << "============================\n";

cout << "Total Accesses: "
     << totalAccesses
     << "\n";

cout << "Hits: "
     << hits
     << "\n";

cout << "Misses: "
     << misses
     << "\n";

cout << "Evictions: "
     << evictions
     << "\n";

double hitRate = 0.0;

if (totalAccesses > 0)
{
    hitRate =
        static_cast<double>(hits)
        / totalAccesses
        * 100.0;
}

cout << fixed
     << setprecision(2);

cout << "Hit Rate: "
     << hitRate
     << "%\n";

return 0;


}

