#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

class BullyElection
{
    int n;
    vector<int> processes;
    int leader;

public:
    BullyElection(const vector<int>& p)
    {
        processes = p;
        sort(processes.begin(), processes.end());
        n = processes.size();
        leader = -1;
        srand(time(nullptr));
    }

    bool responds(int procID)
    {
        int prob = rand() % 10;
        return prob < 8;
    }

    void startElection(int initiator, vector<int> simul_responders)
    {
        if (find(processes.begin(), processes.end(), initiator) == processes.end())
        {
            cout << "\nProcess " << initiator << " not in system!\n";
            return;
        }
        cout << "\nElection started by process " << initiator << "\n";
        int idx = distance(processes.begin(),find(processes.begin(), processes.end(), initiator));
        vector<int> responders;

        for (int hp = idx + 1; hp < n; hp++)
        {
            int higher = processes[hp];
            cout << "Process " << initiator<< " sends election message to process " << higher << "\n";
            if(find(simul_responders.begin(), simul_responders.end(), higher) != simul_responders.end())
            {
                cout << "Process " << higher << " responds to process " << initiator << "\n";
                responders.push_back(higher);
                continue;
            }
            if (responds(higher))
            {
                cout << "Process " << higher << " responds to process " << initiator << "\n";
                responders.push_back(higher);
            }
            else
            {
                cout << "Process " << higher << " does not respond to process " << initiator << "\n";
            }
        }

        if (!responders.empty())
        {
            cout << "\nProcesses that responded to " << initiator << ": ";
            for (int r : responders) cout << r << " ";
            cout << "\n";
            for (int r : responders)
            {
                startElection(r,responders);
            }
        }
        else
        {
            // No one responded → this initiator becomes leader
            leader = initiator;
            cout << "\nProcess " << initiator << " becomes the leader (coordinator)\n";
            // Broadcast coordinator message
            cout << "Leader " << leader << " sends coordinator message to all processes\n";
            for (int p : processes)
            {
                if (p != leader)
                {
                    cout << "Process " << p << " acknowledges leader " << leader << "\n";
                }
            }
        }
    }

    int getLeader() const{ return leader;}
};

int main()
{
    vector<int> processes = {20, 23, 39, 43, 3, 5, 7, 24, 1};
    BullyElection bully(processes);
    vector<int> initial_reponders ={};
    bully.startElection(7,initial_reponders);
    cout << "\nFinal Leader: " << bully.getLeader() << "\n";
    return 0;
}
