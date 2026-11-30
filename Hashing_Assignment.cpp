#include <iostream>
using namespace std;

const int M = 13;
const int N = 10;
const int MAX_SIZE = 100;
const int NAME_LENGTH = 20;
const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

const int LINEAR = 1;
const int QUADRATIC = 2;
const int DOUBLE_HASH = 3;

int ids[N] = {1001, 1007, 1013, 1021, 1031, 1049, 1057, 1063, 1087, 1091};
char names[N][NAME_LENGTH] = {
    "Andi", "Bima", "Citra", "Dinda", "Eko",
    "Farah", "Galih", "Hana", "Intan", "Joko"};

int divisionHash(int key, int size)
{
    return key % size;
}

int multiplicationHash(int key, int size)
{
    const double A = 0.6180339887;
    double value = key * A;
    double fraction = value - (int)value;
    return (int)(size * fraction);
}

int midSquareHash(int key, int size)
{
    int square = key * key;
    int middle = (square / 1000) % 100;
    return middle % size;
}

int foldingHash(int key, int size)
{
    int first = key / 100;
    int last = key % 100;
    return (first + last) % size;
}

void showHashFunctions(int size)
{
    cout << "\nHASH FUNCTION CALCULATIONS (m = " << size << ")\n";
    cout << "Key\tDivision\tMultiplication\tMid-square\tFolding\n";

    for (int i = 0; i < N; i++)
    {
        cout << ids[i] << "\t"
             << divisionHash(ids[i], size) << "\t\t"
             << multiplicationHash(ids[i], size) << "\t\t"
             << midSquareHash(ids[i], size) << "\t\t"
             << foldingHash(ids[i], size) << "\n";
    }
}

int getStep(int id, int size)
{
    return 1 + id % (size - 1);
}

int getIndex(int id, int attempt, int size, int method)
{
    int home = divisionHash(id, size);

    if (method == LINEAR)
        return (home + attempt) % size;

    if (method == QUADRATIC)
        return (home + attempt + attempt * attempt) % size;

    return (home + attempt * getStep(id, size)) % size;
}

void initializeTable(int keys[], char values[][NAME_LENGTH], int states[], int size)
{
    for (int i = 0; i < size; i++)
    {
        keys[i] = 0;
        values[i][0] = '\0';
        states[i] = EMPTY;
    }
}

void insertOpen(int id, const char name[], int size, int method,
                int keys[], char values[][NAME_LENGTH], int states[],
                int *collisions, int *probes)
{
    int firstDeleted = -1;

    cout << "Probes: ";
    for (int i = 0; i < size; i++)
    {
        int index = getIndex(id, i, size, method);
        if (i > 0)
            cout << " -> ";
        cout << index;
        (*probes)++;

        if (states[index] == OCCUPIED && keys[index] == id)
        {
            int j = 0;
            while (name[j] != '\0' && j < NAME_LENGTH - 1)
            {
                values[index][j] = name[j];
                j++;
            }
            values[index][j] = '\0';
            cout << "\n";
            return;
        }

        if (states[index] == OCCUPIED)
            (*collisions)++;

        if (states[index] == DELETED && firstDeleted == -1)
            firstDeleted = index;

        if (states[index] == EMPTY)
        {
            int target = (firstDeleted == -1) ? index : firstDeleted;
            keys[target] = id;

            int j = 0;
            while (name[j] != '\0' && j < NAME_LENGTH - 1)
            {
                values[target][j] = name[j];
                j++;
            }
            values[target][j] = '\0';
            states[target] = OCCUPIED;
            cout << "\n";
            return;
        }
    }

    if (firstDeleted != -1)
    {
        keys[firstDeleted] = id;
        int j = 0;
        while (name[j] != '\0' && j < NAME_LENGTH - 1)
        {
            values[firstDeleted][j] = name[j];
            j++;
        }
        values[firstDeleted][j] = '\0';
        states[firstDeleted] = OCCUPIED;
        cout << "\n";
    }
    else
    {
        cout << "\nCould not insert " << id << ".\n";
    }
}

void displayOpen(int size, int method, int keys[], char values[][NAME_LENGTH], int states[])
{
    cout << "\n";
    if (method == LINEAR)
        cout << "Linear probing hash table\n";
    else if (method == QUADRATIC)
        cout << "Quadratic probing hash table\n";
    else
        cout << "Double hashing hash table\n";

    for (int i = 0; i < size; i++)
    {
        cout << i << ": ";
        if (states[i] == EMPTY)
            cout << "EMPTY";
        else if (states[i] == DELETED)
            cout << "DELETED";
        else
            cout << keys[i] << " (" << values[i] << ")";
        cout << "\n";
    }
}

bool searchOpen(int id, int size, int method, int keys[],
                char values[][NAME_LENGTH], int states[])
{
    for (int i = 0; i < size; i++)
    {
        int index = getIndex(id, i, size, method);
        if (states[index] == EMPTY)
            break;

        if (states[index] == OCCUPIED && keys[index] == id)
        {
            cout << id << " found: " << values[index] << "\n";
            return true;
        }
    }

    cout << id << " not found.\n";
    return false;
}

void deleteOpen(int id, int size, int method, int keys[], int states[])
{
    for (int i = 0; i < size; i++)
    {
        int index = getIndex(id, i, size, method);
        if (states[index] == EMPTY)
            break;

        if (states[index] == OCCUPIED && keys[index] == id)
        {
            states[index] = DELETED;
            cout << id << " deleted.\n";
            return;
        }
    }

    cout << id << " not found.\n";
}

void showStatistics(int size, int states[], int collisions, int probes)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (states[i] == OCCUPIED)
            count++;
    }

    cout << "Load factor: " << (double)count / size << "\n";
    cout << "Collisions: " << collisions << "\n";
    cout << "Total probes: " << probes << "\n";
}

void runOpenAddressing(int method, int tableSize)
{
    int keys[MAX_SIZE];
    char values[MAX_SIZE][NAME_LENGTH];
    int states[MAX_SIZE];
    int collisions = 0;
    int probes = 0;

    initializeTable(keys, values, states, tableSize);

    cout << "\n===== ";
    if (method == LINEAR)
        cout << "Linear probing";
    else if (method == QUADRATIC)
        cout << "Quadratic probing";
    else
        cout << "Double hashing";
    cout << " (m = " << tableSize << ") =====\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Insert " << ids[i] << " (" << names[i] << ")\n";
        insertOpen(ids[i], names[i], tableSize, method, keys, values, states,
                   &collisions, &probes);
    }

    displayOpen(tableSize, method, keys, values, states);
    showStatistics(tableSize, states, collisions, probes);

    cout << "\nSearch operations\n";
    searchOpen(1031, tableSize, method, keys, values, states);
    searchOpen(1057, tableSize, method, keys, values, states);
    searchOpen(1091, tableSize, method, keys, values, states);
    searchOpen(1200, tableSize, method, keys, values, states);

    cout << "\nDelete operations\n";
    deleteOpen(1031, tableSize, method, keys, states);
    displayOpen(tableSize, method, keys, values, states);
    deleteOpen(1057, tableSize, method, keys, states);
    displayOpen(tableSize, method, keys, values, states);
    deleteOpen(1001, tableSize, method, keys, states);
    displayOpen(tableSize, method, keys, values, states);
}

void initializeChaining(int bucketCount[], int size)
{
    for (int i = 0; i < size; i++)
    {
        bucketCount[i] = 0;
    }
}

void insertChaining(int id, const char name[], int size,
                    int bucketIds[][N], char bucketNames[][N][NAME_LENGTH], int bucketCount[])
{
    int index = id % size;
    int position = bucketCount[index];

    bucketIds[index][position] = id;
    int j = 0;
    while (name[j] != '\0' && j < NAME_LENGTH - 1)
    {
        bucketNames[index][position][j] = name[j];
        j++;
    }
    bucketNames[index][position][j] = '\0';
    bucketCount[index]++;
}

void displayChaining(int size, int bucketIds[][N],
                     char bucketNames[][N][NAME_LENGTH], int bucketCount[])
{
    cout << "\nSeparate chaining table\n";
    for (int i = 0; i < size; i++)
    {
        cout << i << ": ";
        if (bucketCount[i] == 0)
            cout << "EMPTY";

        for (int j = 0; j < bucketCount[i]; j++)
        {
            if (j > 0)
                cout << " -> ";
            cout << bucketIds[i][j] << " (" << bucketNames[i][j] << ")";
        }
        cout << "\n";
    }
}

bool searchChaining(int id, int size, int bucketIds[][N],
                    char bucketNames[][N][NAME_LENGTH], int bucketCount[])
{
    int index = id % size;
    for (int i = 0; i < bucketCount[index]; i++)
    {
        if (bucketIds[index][i] == id)
        {
            cout << id << " found: " << bucketNames[index][i] << "\n";
            return true;
        }
    }
    cout << id << " not found.\n";
    return false;
}

void deleteChaining(int id, int size, int bucketIds[][N],
                    char bucketNames[][N][NAME_LENGTH], int bucketCount[])
{
    int index = id % size;
    for (int i = 0; i < bucketCount[index]; i++)
    {
        if (bucketIds[index][i] == id)
        {
            for (int j = i; j < bucketCount[index] - 1; j++)
            {
                bucketIds[index][j] = bucketIds[index][j + 1];
                int k = 0;
                while (bucketNames[index][j + 1][k] != '\0' && k < NAME_LENGTH - 1)
                {
                    bucketNames[index][j][k] = bucketNames[index][j + 1][k];
                    k++;
                }
                bucketNames[index][j][k] = '\0';
            }
            bucketCount[index]--;
            cout << id << " deleted.\n";
            return;
        }
    }
    cout << id << " not found.\n";
}

void runChaining(int tableSize)
{
    int bucketIds[MAX_SIZE][N];
    char bucketNames[MAX_SIZE][N][NAME_LENGTH];
    int bucketCount[MAX_SIZE];

    initializeChaining(bucketCount, tableSize);

    cout << "\n===== Separate chaining (m = " << tableSize << ") =====\n";
    for (int i = 0; i < N; i++)
    {
        insertChaining(ids[i], names[i], tableSize, bucketIds, bucketNames, bucketCount);
    }

    displayChaining(tableSize, bucketIds, bucketNames, bucketCount);

    cout << "\nSearch operations\n";
    searchChaining(1031, tableSize, bucketIds, bucketNames, bucketCount);
    searchChaining(1057, tableSize, bucketIds, bucketNames, bucketCount);
    searchChaining(1091, tableSize, bucketIds, bucketNames, bucketCount);
    searchChaining(1200, tableSize, bucketIds, bucketNames, bucketCount);

    cout << "\nDelete operations\n";
    deleteChaining(1031, tableSize, bucketIds, bucketNames, bucketCount);
    displayChaining(tableSize, bucketIds, bucketNames, bucketCount);
    deleteChaining(1057, tableSize, bucketIds, bucketNames, bucketCount);
    displayChaining(tableSize, bucketIds, bucketNames, bucketCount);
    deleteChaining(1001, tableSize, bucketIds, bucketNames, bucketCount);
    displayChaining(tableSize, bucketIds, bucketNames, bucketCount);
}

int main()
{
    showHashFunctions(13);

    runChaining(13);
    runOpenAddressing(LINEAR, 13);
    runOpenAddressing(QUADRATIC, 13);
    runOpenAddressing(DOUBLE_HASH, 13);

    cout << "\n===== Final challenge: m = 23 =====\n";
    showHashFunctions(23);
    runChaining(23);
    runOpenAddressing(LINEAR, 23);
    runOpenAddressing(QUADRATIC, 23);
    runOpenAddressing(DOUBLE_HASH, 23);

    return 0;
}
