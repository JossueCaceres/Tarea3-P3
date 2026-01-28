//
// Created by J on 27/01/2026.
//

#ifndef COMMANDCENTER_H
#define COMMANDCENTER_H

#include "Entity.h"
#include <functional>
#include <map>
#include <list>
#include <string>

using Command = std::function<void(const std::list<std::string>&)>;

class CommandCenter {
private:
    Entity& entity;
    std::map<std::string, Command> commands;
    std::list<std::string> history;
    std::map<std::string, std::list<std::pair<std::string, std::list<std::string>>>> macros;

public:
    explicit CommandCenter(Entity& ent);

    void registerCommand(const std::string& name, Command cmd);
    void execute(const std::string& name, const std::list<std::string>& args);
    void removeCommand(const std::string& name);

    void registerMacro(const std::string& name,
                      const std::list<std::pair<std::string, std::list<std::string>>>& steps);
    void executeMacro(const std::string& name);

    void printHistory() const;
    void clearHistory();

    Entity& getEntity() { return entity; }
};

#endif
