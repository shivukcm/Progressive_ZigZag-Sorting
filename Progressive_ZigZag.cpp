#include <iostream>
#include <vector>

using namespace std;

// Utility: swap two values
inline void swapValues(int &x, int &y)
{
    int temp = x;
    x = y;
    y = temp;
}

// ZigZag refinement (bidirectional pass)
void zigZagPass(vector<int> &arr)
{
    bool swapped;

    do {
        swapped = false;

        // Forward pass
        for (size_t i = 0; i < arr.size() - 1; ++i)
        {
            if (arr[i] > arr[i + 1])
            {
                swapValues(arr[i], arr[i + 1]);
                swapped = true;
            }
        }

        // Backward pass
        for (size_t i = arr.size() - 1; i > 0; --i)
        {
            if (arr[i] < arr[i - 1])
            {
                swapValues(arr[i], arr[i - 1]);
                swapped = true;
            }
        }

    } while (swapped);
}

// Progressive Gap ZigZag Sort (PGZS)
void progressiveGapZigZagSort(vector<int> &arr)
{
    int n = arr.size();
    int gap = n;

    // Gap reduction phase
    while (gap > 1)
    {
        gap /= 2;

        for (int i = 0; i + gap < n; ++i)
        {
            if (arr[i] > arr[i + gap])
            {
                swapValues(arr[i], arr[i + gap]);
            }
        }
    }

    // Final ZigZag refinement
    zigZagPass(arr);
}

int main()
{
    vector<int> data = {
        23123,43,4,24,345,44,41,1,5,23,52,54,254,345,345,
        235,63,6356,3463,566,34,353,563,436,23,75,5465,2,1
    };

    progressiveGapZigZagSort(data);

    // Output result
    for (const int &value : data)
    {
        cout << value << " ";
    }

    cout << endl;
    return 0;
}
