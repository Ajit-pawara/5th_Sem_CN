#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

void selectiveRepeat(vector<int> frames, int windowSize)
{
    cout << "Selective Repeat Simulation\n\n";

    int i = 0;

    while (i < frames.size())
    {
        int end = min(i + windowSize, (int)frames.size());

        cout << "Sending window: ";

        for (int j = i; j < end; j++)
            cout << frames[j] << " ";

        cout << endl;

        int errorIndex = i + rand() % (end - i);

        cout << "Frame " << frames[errorIndex] << " lost!\n";

        cout << "Retransmitting frame "
             << frames[errorIndex] << "...\n\n";

        i += windowSize;
    }

    cout << "All frames sent successfully.\n";
}

int main()
{
    srand(time(0));

    vector<int> frames = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    int windowSize = 4;

    selectiveRepeat(frames, windowSize);

    return 0;
}