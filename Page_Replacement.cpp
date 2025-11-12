#include <bits/stdc++.h>
using namespace std;

vector<int> RAM={4,9,3,1};


bool find_in_queue(queue<int> q, int element)
{
    queue<int> temp(q);
    while(!temp.empty())
    {
        if(!temp.front())
        {
            temp.pop();
            continue;
        }
        else if(temp.front()==element)
        {
            return true;
        }
        else
        {
            temp.pop();
        }
    }
    return false;
}

void print_queue(queue<int>q)
{
    while(!q.empty())
    {
        cout<<q.front()<<" ";
        q.pop();
    }
    cout<<"\n";
}

void FIFO(vector<int> refrences)
{
    queue<int> frame;
    for(int i=0;i<RAM.size();i++)
    {
        frame.push(RAM[i]);
    }
    cout<<"\nPages in the RAM: ";
    print_queue(frame);
    cout<<"\n";
    int page_faults=0;
    for(auto i:refrences)
    {
        cout<<"\nAccessing page:"<<i<<endl;
        if(!find_in_queue(frame,i))
        {
            page_faults++;
            cout<<"Page "<<i<<" not found in RAM. fetching page from VRAM.\n";
            cout<<"Removing page: "<<frame.front();
            frame.pop();
            frame.push(i);
            cout<<"Current pages in RAM: ";
            print_queue(frame);
            cout<<"Current Page Faults:"<<page_faults<<endl;

        }
        else
        {
            cout<<"Page "<<i<<" found in RAM.\n";
            cout<<"Current pages in RAM: ";
            print_queue(frame);
            cout<<"Current Page Faults:"<<page_faults<<endl;
        }
    }
    cout<<"\n\nTotal page_faults of FIFO:"<<page_faults<<"\n\n";
}



void print_list(list<int> l)
{
    for(auto i:l)
    {
        cout<<i<<" ";
    }
    cout<<"\n";
}

void LRU(vector<int> references)
{
    list<int> l;
    unordered_map<int,list<int>:: iterator> hashmap;
    int page_fault=0;
    for(auto i:RAM)
    {
        l.push_back(i);
        hashmap[i]=prev(l.end());
    }
    cout<<"\nPages in the RAM: ";
    print_list(l);
    cout<<endl;
    for(auto i:references)
    {
        cout<<"Accessing Page:"<<i<<endl;
        if(hashmap.find(i)!=hashmap.end())
        {
            cout<<"Page found in RAM!!\tAccessing Page\n";
            l.splice(l.begin(),l,hashmap[i]);
            cout<<"Current pages in RAM:";
            print_list(l);
            cout<<"Current page faults: "<<page_fault<<"\n\n";
        }
        else
        {
            cout<<"Page not found in RAM!!\tAccessing it from VRAM\n";
            page_fault++;
            hashmap.erase(l.back());
            l.pop_back();
            l.push_front(i);
            hashmap[i]=l.begin();
            cout<<"Current pages in RAM:";
            print_list(l);
            cout<<"Current page faults: "<<page_fault<<"\n\n";
        }
    }
    cout<<"\n\nTotal Page faults in LRU: "<<page_fault<<"\n\n";
}

int find_worst_page(vector<int> frame, vector<int> future_refrences)
{
    int n=frame.size(),m=future_refrences.size();
    vector<int> distances(n,m+1);
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            if(frame[i]==future_refrences[j])
            {
                distances[i]=j;
                break;
            }
        }
    }
    int dist=INT_MIN, idx=-1;
    for(int i=0;i<n;i++)
    {
        if(distances[i]>dist)
        {
            dist=distances[i];
            idx=i;
        }
    }
    if(idx>=0 && idx<n)
    {
        return idx;
    }
    return -1;
}

void print_frame(vector<int> v)
{
    for(auto i:v)
    {
        cout<<i<<" ";
    }
    cout<<"\n";
}

bool find_in_vector(vector<int> v, int elem)
{
    for(auto a:v)
    {
        if(!a) continue;
        if(a==elem)
        {
            return true;
        }
    }
    return false;
}

void Optimal_page_replacement(vector<int> references)
{
    vector<int> frame;
    for(auto i:RAM)
    {
        frame.push_back(i);
    }
    cout<<"\nPages present in RAM: ";
    print_frame(frame);
    int page_faults=0;
    for(int k=0;k<references.size();k++)
    {
        cout<<"\nProcessing page: "<<references[k]<<endl;
        if(!find_in_vector(frame,references[k]))
        {
            cout<<"Page not found in RAM!!! \tfetching it from VRAM.\n";
            page_faults++;
            vector<int> subvec(references.begin()+k+1 , references.end());
            int idx=find_worst_page(frame,subvec);
            if(idx!=-1)
            {
                cout<<"Removing page: "<<frame[idx]<<endl;
                frame[idx]=references[k];
                cout<<"Current page faults: "<<page_faults<<endl;
                cout<<"Current pages in RAM: ";
                print_frame(frame);
            }
        }
        else
        {
            cout<<"Page found in RAM!!!\n";
            cout<<"Current page faults: "<<page_faults<<endl;
            cout<<"Current pages in RAM: ";
            print_frame(frame);
        }
    }
    cout<<"\n\nTotal page faults in Optimal Page Replacement Algorithm are: "<<page_faults<<"\n\n";
}


int main()
{
    vector<int> refrences={1,2,3,1,4,2,5,6,2,7,2,6,8,6,9,5,2,9,7,3,4,9};
    auto it={4,9,3,1};
    cout<<"Implementing with FIFO!!!"<<endl;
    FIFO(refrences);
    cout<<"\n\n";
    cout<<"Implementing with LRU!!!"<<endl;
    LRU(refrences);
    cout<<"\n\n";
    cout<<"Implementing with Optimal Page Replacemnet!!!"<<endl;
    Optimal_page_replacement(refrences);
    return 0;
}