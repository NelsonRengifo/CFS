#include "../../include/jobGenerator.h"
#include "../../include/shuffle.h"

#include <algorithm>
#include <random>

std::vector<Process> generate(size_t numberOfJobs, bool randomVruntimes)
{
    std::vector<Process> jobs;

    jobs.reserve(numberOfJobs);

    std::mt19937_64 engine(1);
    std::uniform_int_distribution<int> randomNumber(0, static_cast<int>(numberOfJobs));

    int PID = 1;
    int vruntime = 0;

    for (size_t i = 0; i < numberOfJobs; ++i)
    {
        Process p{PID, 100};

        if (randomVruntimes)
        {
            vruntime = randomNumber(engine);
        }

        p.setvruntime(vruntime);
        jobs.push_back(p);
        ++PID;
    }

    std::shuffle(jobs.begin(), jobs.end(), engine);

    return jobs;
}