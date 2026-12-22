#pragma once

#include "Process.h"

#include <unordered_map>
#include <memory>
#include <optional>

class ProcessManager
{
private:
    int PID;

    std::unordered_map<int, std::unique_ptr<Process>> processes;

public:
    ProcessManager();

    int create(const int length, const int nice = 0);
    bool destroy(const int PID);
    std::optional<State> status(const int PID) const;
};