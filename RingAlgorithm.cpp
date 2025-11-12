#include <iostream>
#include <vector>
using namespace std;

class RingElection
{
    int n;
    vector<int> processes;
    int leader;

public:
    RingElection(const vector<int>& p) : processes(p), leader(-1), n(p.size()) {}

    int getNextIndex(int index)
    {
        return (index + 1) % n;
    }

    void startElection(int initiatorIndex)
    {
        int currentIndex = initiatorIndex;
        int maxID = processes[initiatorIndex];
        int message = maxID;
        cout << "Election started by process " << processes[initiatorIndex] << "\n";
        string curr_ids=to_string(message);
        cout<<"\nCurrent appended process ID's : ["<<curr_ids<<"]\n";
        cout<<"Current maximum process ID: "<<message<<endl;
        currentIndex = getNextIndex(currentIndex);
        while(currentIndex != initiatorIndex)
        {
            curr_ids+=',' + to_string(processes[currentIndex]);
            cout<<"\nCurrent appended process ID's : ["<<curr_ids<<"]\n";
            if(processes[currentIndex] > message)
            {
                message = processes[currentIndex];
            }
            cout<<"Current maximum process ID: "<<message<<endl;
            currentIndex = getNextIndex(currentIndex);
        }

        leader = message;
        cout << "\n\nLeader elected is process " << leader << "\n";
    }
};

int main()
{
    vector<int> processes = {20, 23, 5, 3, 7, 4, 1, 11, 0, 15, 19};
    RingElection ring(processes);
    ring.startElection(2);
    return 0;
}
