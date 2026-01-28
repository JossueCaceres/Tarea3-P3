//
// Created by J on 27/01/2026.
//

#include "CommandCenter.h"
#include <iostream>
#include <stdexcept>

CommandCenter::CommandCenter(Entity& ent) : entity(ent) {}

void CommandCenter::registerCommand(const std::string& name, Command cmd) {
    commands[name] = cmd;
}

void CommandCenter::execute(const std::string& name, const std::list<std::string>& args) {
    std::map<std::string, Command>::iterator it = commands.find(name);

    if (it == commands.end()) {
        std::cout << "Error: Comando '" << name << "' no encontrado" << std::endl;
        return;
    }

    std::string before = entity.getStatusString();

    try {
        it->second(args);
        std::string after = entity.getStatusString();

        std::string log = "Ejecutado [" + name + "] -> " + before + " => " + after;
        history.push_back(log);

    } catch (const std::exception& e) {
        std::cout << "Error al ejecutar '" << name << "': " << e.what() << std::endl;
    }
}

void CommandCenter::removeCommand(const std::string& name) {
    std::map<std::string, Command>::iterator it = commands.find(name);

    if (it != commands.end()) {
        commands.erase(it);
        std::cout << "Comando '" << name << "' eliminado" << std::endl;
    } else {
        std::cout << "Comando '" << name << "' no existe" << std::endl;
    }
}

void CommandCenter::registerMacro(const std::string& name,
                                  const std::list<std::pair<std::string, std::list<std::string>>>& steps) {
    macros[name] = steps;
}

void CommandCenter::executeMacro(const std::string& name) {
    std::map<std::string, std::list<std::pair<std::string, std::list<std::string>>>>::iterator macroIt;
    macroIt = macros.find(name);

    if (macroIt == macros.end()) {
        std::cout << "Error: Macro '" << name << "' no encontrado" << std::endl;
        return;
    }

    std::cout << "\n>>> Ejecutando macro [" << name << "]" << std::endl;

    const std::list<std::pair<std::string, std::list<std::string>>>& steps = macroIt->second;
    std::list<std::pair<std::string, std::list<std::string>>>::const_iterator stepIt;

    for (stepIt = steps.begin(); stepIt != steps.end(); ++stepIt) {
        const std::string& cmdName = stepIt->first;
        const std::list<std::string>& cmdArgs = stepIt->second;

        std::map<std::string, Command>::iterator cmdIt = commands.find(cmdName);
        if (cmdIt == commands.end()) {
            std::cout << "Error: Comando '" << cmdName << "' no existe, deteniendo macro" << std::endl;
            return;
        }

        execute(cmdName, cmdArgs);
    }

    std::cout << "Macro [" << name << "] completado" << std::endl;
}

void CommandCenter::printHistory() const {
    std::cout << "\n=== HISTORIAL ===" << std::endl;

    if (history.empty()) {
        std::cout << "(vacio)" << std::endl;
        return;
    }

    std::list<std::string>::const_iterator it;
    int count = 1;

    for (it = history.begin(); it != history.end(); ++it) {
        std::cout << count++ << ". " << *it << std::endl;
    }
}

void CommandCenter::clearHistory() {
    history.clear();
}
