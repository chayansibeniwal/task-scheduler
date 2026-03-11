#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <thread>
#include <chrono>
#include <windows.h>
using namespace std;

struct Task
{
    string id;
    string name;
    int priority;
    vector<string> depends_on;
    int duration_ms;
};

struct Compare
{
    bool operator()(Task* a, Task* b)
    {
        return a->priority > b->priority;
    }
};

void executeTask(Task* task)
{
    cout << "Starting task: " << task->id << endl;

    Sleep(task->duration_ms);

    cout << "Completed task: " << task->id << endl;
}

void buildGraph(
    unordered_map<string, Task>& tasks,
    unordered_map<string, vector<string>>& graph,
    unordered_map<string, int>& indegree)
{
    for (auto& pair : tasks)
    {
        indegree[pair.first] = 0;
    }

    for (auto& pair : tasks)
    {
        string id = pair.first;
        Task& task = pair.second;

        for (auto& dep : task.depends_on)
        {
            graph[dep].push_back(id);
            indegree[id]++;
        }
    }
}

bool detectCycle(
    unordered_map<string, vector<string>>& graph,
    unordered_map<string, int> indegree)
{
    queue<string> q;

    for (auto& pair : indegree)
    {
        if (pair.second == 0)
        {
            q.push(pair.first);
        }
    }

    int visited = 0;

    while (!q.empty())
    {
        string current = q.front();
        q.pop();

        visited++;

        for (auto& neighbor : graph[current])
        {
            indegree[neighbor]--;

            if (indegree[neighbor] == 0)
            {
                q.push(neighbor);
            }
        }
    }

    return visited != indegree.size();
}

void scheduler(
    unordered_map<string, Task>& tasks,
    unordered_map<string, vector<string>>& graph,
    unordered_map<string, int>& indegree)
{
    priority_queue<Task*, vector<Task*>, Compare> ready;

    for (auto& pair : indegree)
    {
        if (pair.second == 0)
        {
            ready.push(&tasks[pair.first]);
        }
    }

    while (!ready.empty())
    {
        Task* task = ready.top();
        ready.pop();

        executeTask(task);

        for (auto& neighbor : graph[task->id])
        {
            indegree[neighbor]--;

            if (indegree[neighbor] == 0)
            {
                ready.push(&tasks[neighbor]);
            }
        }
    }
}

int main()
{
    unordered_map<string, Task> tasks;

    Task A;
    A.id = "A";
    A.name = "Download Data";
    A.priority = 1;
    A.duration_ms = 2000;

    Task B;
    B.id = "B";
    B.name = "Clean Data";
    B.priority = 2;
    B.depends_on.push_back("A");
    B.duration_ms = 3000;

    Task C;
    C.id = "C";
    C.name = "Train Model";
    C.priority = 1;
    C.depends_on.push_back("B");
    C.duration_ms = 4000;

    tasks["A"] = A;
    tasks["B"] = B;
    tasks["C"] = C;

    unordered_map<string, vector<string>> graph;
    unordered_map<string, int> indegree;

    buildGraph(tasks, graph, indegree);

    if (detectCycle(graph, indegree))
    {
        cout << "Cycle detected in tasks!" << endl;
        return 0;
    }

    scheduler(tasks, graph, indegree);

    return 0;
}