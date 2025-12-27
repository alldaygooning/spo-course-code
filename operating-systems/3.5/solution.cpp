#include <list>
#include <unordered_map>

struct ThreadState {
    bool blocked;
    bool finished;
    int timeLeft;
};

std::list<int> readyQueue;
std::unordered_map<int, ThreadState> threads;
int currentTID = -1;
int quantum = 0;
int timeSlice = 0;
int usedTime = 0;

void scheduler_setup(int timeslice) {
    readyQueue.clear();
    threads.clear();
    currentTID = -1;
    quantum = timeslice;
    timeSlice = timeslice;
    usedTime = 0;
}

void new_thread(int thread_id) {
    threads[thread_id] = {false, false, timeSlice};
    if (currentTID == -1) {
        currentTID = thread_id;
        usedTime = 0;
    } else {
        readyQueue.push_back(thread_id);
    }
}

void exit_thread() {
    if (currentTID != -1) {
        threads[currentTID].finished = true;
        currentTID = -1;
        if (!readyQueue.empty()) {
            currentTID = readyQueue.front();
            readyQueue.pop_front();
            usedTime = 0;
        }
    }
}

void block_thread() {
    if (currentTID != -1) {
        threads[currentTID].blocked = true;
        currentTID = -1;
        if (!readyQueue.empty()) {
            currentTID = readyQueue.front();
            readyQueue.pop_front();
            usedTime = 0;
        }
    }
}

void wake_thread(int thread_id) {
    if (threads.find(thread_id) != threads.end()) {
        threads[thread_id].blocked = false;
        threads[thread_id].timeLeft = timeSlice;
        if (currentTID == -1) {
            currentTID = thread_id;
            usedTime = 0;
        } else {
            readyQueue.push_back(thread_id);
        }
    }
}

void timer_tick() {
    if (currentTID != -1) {
        usedTime++;
        if (usedTime >= quantum) {
            threads[currentTID].timeLeft = timeSlice;
            readyQueue.push_back(currentTID);
            currentTID = -1;
            if (!readyQueue.empty()) {
                currentTID = readyQueue.front();
                readyQueue.pop_front();
                usedTime = 0;
            }
        }
    }
}

int current_thread() {
    if (currentTID != -1 && !threads[currentTID].blocked && !threads[currentTID].finished) {
        return currentTID;
    }
    return -1;
}
