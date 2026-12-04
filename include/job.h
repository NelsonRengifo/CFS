#pragma once

/*
    The scheduler sets the job id.
    Remember to update vruntime and runtime as the job runs.
    REFACTOR enum to enum class.
*/

enum Status
{
    DONE = 0,
    RUNNING = 1,
    READY = 2,
    BLOCKED = 3
};

class Job
{
private:
    unsigned int id;
    Status status;
    char name;
    unsigned int jobLength;
    unsigned int vruntime;
    unsigned int runTime;
    int nice;

public:
    explicit Job(char name, unsigned int jobLength, int niceness = 0);
    void setId(unsigned int id);
    unsigned int getId() const;
    void setStatus(Status status);
    Status getStatus() const;
    char getName() const;
    unsigned int getJobLength();
    void updateVRuntime(unsigned int time);
    unsigned int getvruntime() const;
    int getNice() const;
    unsigned int getRuntime() const;
    void updateRuntime(unsigned int time);
};