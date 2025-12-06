#pragma once

#include <memory>
#include <fstream>
#include <iostream>

class NPC;

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onKill(const NPC& killer, const NPC& victim) = 0;
};

class ConsoleObserver : public Observer {
public:
    void onKill(const NPC& killer, const NPC& victim) override;
};

class FileObserver : public Observer {
private:
    std::ofstream log_file_;
    
public:
    explicit FileObserver(const std::string& filename);
    ~FileObserver() override;
    
    void onKill(const NPC& killer, const NPC& victim) override;
};
