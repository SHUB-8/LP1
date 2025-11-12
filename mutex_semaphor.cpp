#include <bits/stdc++.h>
#include <semaphore.h>
#include <mutex>
#include <chrono>

using namespace std;

const int BUFFER_SIZE = 10;
const int MAX_ITEMS = 100;

queue<int> buffer;
mutex mtx;
sem_t empty_semaphore;
sem_t full_semaphore;
int produced = 0, consumed = 10, items = 0;

void producer()
{
    while (produced < MAX_ITEMS)
    {
        sem_wait(&empty_semaphore);
        mtx.lock();

        buffer.push(items++);
        cout << "Produced item " << items << " Buffer size: " << buffer.size() << endl;
        produced++;

        mtx.unlock();
        sem_post(&full_semaphore);
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void consumer()
{
    while (consumed < MAX_ITEMS)
    {
        sem_wait(&full_semaphore);
        mtx.lock();

        buffer.pop();
        cout << "Consumed item " << items << " Buffer size: " << buffer.size() << endl;
        consumed++;

        mtx.unlock();
        sem_post(&empty_semaphore);
        this_thread::sleep_for(chrono::milliseconds(120));
    }
}

int main()
{
    cout << "Buffer size: " << BUFFER_SIZE << endl;
    cout << "Total items: " << MAX_ITEMS << endl;

    sem_init(&empty_semaphore, 0, BUFFER_SIZE);
    sem_init(&full_semaphore, 0, 0);

    thread producer_thread(producer);
    thread consumer_thread(consumer);

    producer_thread.join();
    consumer_thread.join();

    sem_destroy(&empty_semaphore);
    sem_destroy(&full_semaphore);

    cout << "Completed successfully]\n";
    return 0;
}