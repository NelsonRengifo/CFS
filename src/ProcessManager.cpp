#include "ProcessManager.h"

ProcessManager::ProcessManager() : PID(1) {}

bool ProcessManager::destroy(const int PID)
{
    // 1. remove from tree (pass it to CFS via const Process *process via .get())

    if (processes.contains(PID))
    {
        processes.erase(PID);
        return true;
    }

    return false;
}

int ProcessManager::create(const int length, const int nice)
{
    if (nice < -20 || nice > 19)
    {
        throw std::invalid_argument("invalid number");
    }

    Process p{PID, nice, length};
    std::unique_ptr<Process> pptr = std::make_unique<Process>(p);
    processes[PID] = std::move(pptr);

    return PID++;
}

std::optional<State> ProcessManager::status(const int PID) const
{
    if (processes.contains(PID))
    {
        const Process *const pptr = processes.at(PID).get();
        return pptr->getState();
    }

    return std::nullopt;
}