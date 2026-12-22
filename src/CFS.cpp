#include "CFS.h"

CFS::CFS() : schedLatency(48), minGranularity(6.0) {}

int CFS::timeSlice(const Process *pptr) const
{
    int timeSlice = (pptr->getWeight() / AVL.getTotalWeight()) * schedLatency;
    return timeSlice < minGranularity ? minGranularity : timeSlice;
}

bool CFS::insert(Process *pptr, const int runtime)
{
    /* Ensure Process DNE in tree */

    if (AVL.contains(pptr))
    {
        return false;
    }

    if (pptr->getState() == State::NEW)
    {
        int index = pptr->getNice() + 20;
        pptr->setWeight(niceToWeight[index]);
    }

    int newvruntime = (pptr->getvruntime() + (pptr->getWeight() / AVL.getTotalWeight())) * runtime;

    pptr->setState(State::READY);
    pptr->setvruntime(newvruntime);
    AVL.insert(pptr);
    return true;
}

bool CFS::remove(const Process *pptr)
{
    return AVL.remove(pptr);
}

Process *CFS::next() const
{
    return AVL.getMin();
}