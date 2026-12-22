#pragma once

enum class State
{
    NEW,
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
};

class Process
{
private:
    int PID;
    int nice;
    int jobLength;
    int weight;
    int vruntime;
    int runtime;
    State state{State::NEW};

public:
    explicit Process(const int PID, const int jobLength, const int nice = 0);

    int getPID() const;
    int getNice() const;
    int getWeight() const;
    int getJobLength() const;
    int getvruntime() const;
    int getruntime() const;
    State getState() const;

    void setvruntime(const int vruntime);
    void setruntime(const int runtime);
    void setState(const State state);
    void setWeight(const int weight);
};