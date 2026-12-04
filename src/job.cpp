#include "job.h"

Job::Job(char name, unsigned int jobLength, int nice) : nice(nice), name(name), jobLength(jobLength), id(0), status(Status::READY), vruntime(0), runTime(0) {}

void Job::setId(unsigned int id)
{
    this->id = id;
}

unsigned int Job::getId() const
{
    return id;
}

void Job::setStatus(Status status)
{
    this->status = status;
}

Status Job::getStatus() const
{
    return status;
}

char Job::getName() const
{
    return name;
}

unsigned int Job::getJobLength()
{
    return jobLength;
}

void Job::updateVRuntime(unsigned int time)
{
    this->vruntime += time;
}

unsigned int Job::getvruntime() const
{
    return vruntime;
}

int Job::getNice() const
{
    return nice;
}

unsigned int Job::getRuntime() const
{
    return runTime;
}

void Job::updateRuntime(unsigned int time)
{
    this->runTime += time;
}