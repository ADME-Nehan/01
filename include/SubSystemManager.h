#ifndef SUBSYSTEMMANAGER_H
#define SUBSYSTEMMANAGER_H

class SubSystemManager {
public:
    virtual void initialize() = 0;
    virtual void operate() = 0;
    virtual ~SubSystemManager() {}
};

#endif
