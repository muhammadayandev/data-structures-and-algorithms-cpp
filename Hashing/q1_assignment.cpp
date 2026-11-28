
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


// ==========================================
// PART 1: RADIX SORT
// ==========================================

// Stable Counting Sort pass based on word length
void countingSortByLengthDigit(string words[], int n, int exp)
{
    string* output = new string[n];
    int count[10] = {0};

    // Count occurrences of each digit
    for(int i = 0; i < n; i++)
    {
        int digit = (words[i].length() / exp) % 10;
        count[digit]++;
    }

    // Cumulative count
    for(int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    // Traverse backwards to maintain stability
    for(int i = n - 1; i >= 0; i--)
    {
        int digit = (words[i].length() / exp) % 10;

        output[count[digit] - 1] = words[i];

        count[digit]--;
    }

    // Copy sorted words back
    for(int i = 0; i < n; i++)
    {
        words[i] = output[i];
    }

    delete[] output;
}


// LSD Radix Sort based on word length
void radixSortByLength(string words[], int n)
{
    int maxLength = 0;

    // Find maximum word length
    for(int i = 0; i < n; i++)
    {
        if(words[i].length() > maxLength)
        {
            maxLength = words[i].length();
        }
    }

    // Sort units, tens, hundreds digits
    for(int exp = 1; maxLength / exp > 0; exp *= 10)
    {
        countingSortByLengthDigit(words, n, exp);
    }
}


// ==========================================
// PART 2: DOUBLE HASHING
// ==========================================

class DoubleHashTable
{
    private:

    string* table;
    int* placementProbes;

    int tableSize;
    int totalWords;
    int S; //roll sum


    // Calculate key using ASCII values
    int makeKey(string word)
    {
        int sum = 0;

        for(int i = 0; i < word.length(); i++)
        {
            sum += (unsigned char)word[i];
        }

        return sum + S;
    }


    // Primary Hash Function
    int h1(int key)
    {
        return key % tableSize;
    }


    // Secondary Hash Function
    int h2(int key)
    {
        return 7 - (key % 7);
    }


    // Check whether a number is prime
    bool isPrime(int number)
    {
        if(number < 2)
            return false;

        for(int i = 2; i * i <= number; i++)
        {
            if(number % i == 0)
                return false;
        }

        return true;
    }


    // Find next prime greater than given number
    int nextPrimeAfter(int number)
    {
        int candidate = number + 1;

        while(!isPrime(candidate))
        {
            candidate++;
        }

        return candidate;
    }


    // Insert without checking load factor
    bool placeWithoutResize(string word, int& probesUsed)
    {
        int key = makeKey(word);

        int index = h1(key);
        int step = h2(key);

        probesUsed = 0;

        for(int i = 0; i < tableSize; i++)
        {
            int newIndex = (index + i * step) % tableSize;

            probesUsed++;

            if(table[newIndex] == "")
            {
                table[newIndex] = word;

                placementProbes[newIndex] = probesUsed;

                return true;
            }
        }

        return false;
    }


    // Resize and rehash all existing words
    void resizeAndRehash()
    {
        int oldSize = tableSize;

        string* oldTable = table;
        int* oldProbes = placementProbes;

        // New size = next prime greater than 2 * old size
        tableSize = nextPrimeAfter(2 * oldSize);

        table = new string[tableSize];

        placementProbes = new int[tableSize];

        // Initialize new table
        for(int i = 0; i < tableSize; i++)
        {
            table[i] = "";
            placementProbes[i] = 0;
        }

        // Reinsert all existing words
        for(int i = 0; i < oldSize; i++)
        {
            if(oldTable[i] != "")
            {
                int probes = 0;

                placeWithoutResize(oldTable[i], probes);
            }
        }

        delete[] oldTable;
        delete[] oldProbes;
    }


    public:

    // ======================================
    // CONSTRUCTOR
    // ======================================

    DoubleHashTable(int size, int digitSum)
    {
        tableSize = size;
        S = digitSum;
        totalWords = 0;

        table = new string[tableSize];

        placementProbes = new int[tableSize];

        for(int i = 0; i < tableSize; i++)
        {
            table[i] = "";
            placementProbes[i] = 0;
        }
    }


    // ======================================
    // INSERT FUNCTION
    // ======================================

    bool insert(string word)
    {
        int index, probes;

        // Avoid duplicate words
        if(search(word, index, probes))
        {
            cout << word << " already exists!" << endl;
            return false;
        }

        int insertionProbes = 0;

        if(!placeWithoutResize(word, insertionProbes))
        {
            cout << "Probe sequence exhausted for "
                 << word << endl;

            return false;
        }

        totalWords++;

        // Check load factor after insertion
        if(loadFactor() > 0.7)
        {
            cout << "\nResizing Hash Table..." << endl;

            resizeAndRehash();
        }

        return true;
    }


    // ======================================
    // SEARCH FUNCTION
    // ======================================

    bool search(string word, int& foundIndex, int& probesUsed)
    {
        int key = makeKey(word);

        int index = h1(key);
        int step = h2(key);

        probesUsed = 0;
        foundIndex = -1;

        for(int i = 0; i < tableSize; i++)
        {
            int newIndex = (index + i * step) % tableSize;

            probesUsed++;

            // Empty slot means word does not exist
            if(table[newIndex] == "")
            {
                return false;
            }

            // Word found
            if(table[newIndex] == word)
            {
                foundIndex = newIndex;

                return true;
            }
        }

        return false;
    }


    // ======================================
    // LOAD FACTOR
    // ======================================

    double loadFactor()
    {
        return (double)totalWords / tableSize;
    }


    // ======================================
    // DISPLAY FUNCTION
    // ======================================

    void display()
    {
        cout << "\n========== HASH TABLE ==========\n";

        for(int i = 0; i < tableSize; i++)
        {
            if(table[i] != "")
            {
                cout << "Index: " << i
                     << " | Word: " << table[i]
                     << " | Length: " << table[i].length()
                     << " | Probes: " << placementProbes[i]
                     << endl;
            }
        }

        cout << "\nTable Size: " << tableSize;

        cout << "\nTotal Words: " << totalWords;

        cout << "\nLoad Factor: "
             << fixed << setprecision(2)
             << loadFactor();

        cout << "\n================================\n";
    }


    // Destructor
    ~DoubleHashTable()
    {
        delete[] table;
        delete[] placementProbes;
    }
};


// ==========================================
// PART 3: MAIN FUNCTION
// ==========================================

int main()
{
    // Roll number: 25P-0600
    // S = 2 + 5 + 0 + 6 + 0 + 0 = 13

    int S = 13;

    string words[10] =
    {
        "Kindness",
        "Politeness",
        "Understandable",
        "Empathy",
        "Knowledge",
        "Gratitude",
        "Patience",
        "Righteous",
        "Appreciate",
        "Easy"
    };


    // STEP 1: Display original words

    cout << "Original Words:\n";

    for(int i = 0; i < 10; i++)
    {
        cout << words[i] << " - Length: "
             << words[i].length() << endl;
    }


    // STEP 2: Apply Radix Sort

    radixSortByLength(words, 10);

    cout << "\nWords After Radix Sort:\n";

    for(int i = 0; i < 10; i++)
    {
        cout << words[i] << " - Length: "
             << words[i].length() << endl;
    }


    // STEP 3: Create Hash Table

    DoubleHashTable ht(20, S);


    // STEP 4: Insert sorted words

    cout << "\nInserting Words:\n";

    for(int i = 0; i < 10; i++)
    {
        if(ht.insert(words[i]))
        {
            cout << "Inserted: " << words[i] << endl;
        }
    }


    // STEP 5: Display Hash Table

    ht.display();


    // STEP 6: Search Empathy

    cout << "\nSearching Empathy:\n";

    int index, probes;

    if(ht.search("Empathy", index, probes))
    {
        cout << "Empathy found at index: " << index << endl;

        cout << "Probes: " << probes << endl;
    }
    else
    {
        cout << "Empathy: Not memorized" << endl;
    }


    // STEP 7: Search Courage

    cout << "\nSearching Courage:\n";

    if(ht.search("Courage", index, probes))
    {
        cout << "Courage found at index: " << index << endl;

        cout << "Probes: " << probes << endl;
    }
    else
    {
        cout << "Courage: Not memorized" << endl;

        cout << "Probes checked: " << probes << endl;
    }

    return 0;
}
