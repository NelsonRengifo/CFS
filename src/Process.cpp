#include "Process.h"

Process::Process(const int PID, const int jobLength, const int nice)
    : PID(PID),
      nice(nice),
      weight(1024),
      jobLength(jobLength),
      vruntime(0),
      runtime(0),
      state(State::NEW)
{
}

int Process::getPID() const
{
    return PID;
}

int Process::getNice() const
{
    return nice;
}

int Process::getWeight() const
{
    return weight;
}

int Process::getJobLength() const
{
    return jobLength;
}

int Process::getruntime() const
{
    return runtime;
}

State Process::getState() const
{
    return state;
}

int Process::getvruntime() const
{
    return vruntime;
}

void Process::setvruntime(const int vruntime)
{
    this->vruntime = vruntime;
}

void Process::setruntime(const int runtime)
{
    this->runtime = runtime;
}

void Process::setState(const State state)
{
    this->state = state;
}

void Process::setWeight(const int weight)
{
    this->weight = weight;
}