#include "CommandCenter.h"
#include <iostream>
#include <sstream>

// FUNCION LIBRE: comando status
void commandStatus(Entity& entity, const std::list<std::string>& args) {
    if (!args.empty()) {
        throw std::invalid_argument("status no requiere argumentos");
    }
    entity.printStatus();
}

// FUNCTOR: contador de usos
class DamageWithCounter {
private:
    Entity& entity;
    int useCount;

public:
    DamageWithCounter(Entity& ent) : entity(ent), useCount(0) {}

    void operator()(const std::list<std::string>& args) {
        if (args.size() != 1) {
            throw std::invalid_argument("damage requiere 1 argumento");
        }

        double amount = std::stod(args.front());
        if (amount < 0) {
            throw std::invalid_argument("damage debe ser positivo");
        }

        entity.damage(amount);
        useCount++;

        std::cout << "  -> Danio aplicado: " << amount << " (usado " << useCount << " veces)" << std::endl;
    }

    int getUseCount() const { return useCount; }
};

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   CommandCenter++ - Motor de Comandos" << std::endl;
    std::cout << "========================================\n" << std::endl;

    Entity player("Jugador1");
    CommandCenter center(player);

    std::cout << "=== ESTADO INICIAL ===" << std::endl;
    player.printStatus();
    std::cout << std::endl;

    // REGISTRO DE COMANDOS ====================
    std::cout << ">>> Registrando comandos..." << std::endl;

    // 1. FUNCION LIBRE
    center.registerCommand("status", [&](const std::list<std::string>& args) {
        commandStatus(player, args);
    });
    std::cout << "  [OK] Comando 'status' (funcion libre)" << std::endl;

    // 2. LAMBDA con captura
    center.registerCommand("move", [&player](const std::list<std::string>& args) {
        if (args.size() != 2) {
            throw std::invalid_argument("move requiere 2 argumentos (x, y)");
        }

        auto it = args.begin();
        double dx = std::stod(*it++);
        double dy = std::stod(*it);

        player.move(dx, dy);
        std::cout << "  -> Movido a (" << player.getX() << ", " << player.getY() << ")" << std::endl;
    });
    std::cout << "  [OK] Comando 'move' (lambda)" << std::endl;

    center.registerCommand("heal", [&player](const std::list<std::string>& args) {
        if (args.size() != 1) {
            throw std::invalid_argument("heal requiere 1 argumento");
        }

        double amount = std::stod(args.front());
        if (amount < 0) {
            throw std::invalid_argument("heal debe ser positivo");
        }

        player.heal(amount);
        std::cout << "  -> Curado: +" << amount << " HP" << std::endl;
    });
    std::cout << "  [OK] Comando 'heal' (lambda)" << std::endl;

    // 3. FUNCTOR
    DamageWithCounter damageCmd(player);
    center.registerCommand("damage", damageCmd);
    std::cout << "  [OK] Comando 'damage' (functor con contador)" << std::endl;

    center.registerCommand("reset", [&player](const std::list<std::string>& args) {
        if (!args.empty()) {
            throw std::invalid_argument("reset no requiere argumentos");
        }
        player.reset();
        std::cout << "  -> Entidad reseteada" << std::endl;
    });
    std::cout << "  [OK] Comando 'reset' (lambda)" << std::endl;

    center.registerCommand("energy", [&player](const std::list<std::string>& args) {
        if (args.size() != 1) {
            throw std::invalid_argument("energy requiere 1 argumento");
        }

        double amount = std::stod(args.front());
        player.addEnergy(amount);
        std::cout << "  -> Energia: " << (amount > 0 ? "+" : "") << amount << std::endl;
    });
    std::cout << "  [OK] Comando 'energy' (lambda)" << std::endl;

    center.registerCommand("levelup", [&player](const std::list<std::string>& args) {
        if (!args.empty()) {
            throw std::invalid_argument("levelup no requiere argumentos");
        }
        player.levelUp();
        std::cout << "  -> Nivel aumentado a " << player.getLevel() << std::endl;
    });
    std::cout << "  [OK] Comando 'levelup' (lambda)" << std::endl;

    // EJEMPLOS DE EJECUCION ====================
    std::cout << "\n>>> EJEMPLOS: Funcion libre (status)" << std::endl;
    std::list<std::string> empty;
    center.execute("status", empty);
    center.execute("status", empty);
    center.execute("status", empty);

    std::cout << "\n>>> EJEMPLOS: Lambda (move)" << std::endl;
    std::list<std::string> moveArgs1 = {"10", "5"};
    center.execute("move", moveArgs1);

    std::list<std::string> moveArgs2 = {"3.5", "7.2"};
    center.execute("move", moveArgs2);

    std::list<std::string> moveArgs3 = {"-5", "10"};
    center.execute("move", moveArgs3);

    std::cout << "\n>>> EJEMPLOS: Lambda (heal)" << std::endl;
    std::list<std::string> healArgs1 = {"15"};
    center.execute("heal", healArgs1);

    std::list<std::string> healArgs2 = {"5.5"};
    center.execute("heal", healArgs2);

    std::list<std::string> healArgs3 = {"200"};
    center.execute("heal", healArgs3);

    std::cout << "\n>>> EJEMPLOS: Functor (damage)" << std::endl;
    std::list<std::string> dmgArgs1 = {"10"};
    center.execute("damage", dmgArgs1);

    std::list<std::string> dmgArgs2 = {"5.5"};
    center.execute("damage", dmgArgs2);

    std::list<std::string> dmgArgs3 = {"15"};
    center.execute("damage", dmgArgs3);

    // VALIDACION DE ERRORES ====================
    std::cout << "\n>>> PRUEBAS DE VALIDACION" << std::endl;

    std::cout << "Comando inexistente:" << std::endl;
    center.execute("attack", empty);

    std::cout << "\nArgumentos incorrectos:" << std::endl;
    std::list<std::string> wrongArgs = {"10"};
    center.execute("move", wrongArgs);

    std::list<std::string> negativeHeal = {"-10"};
    center.execute("heal", negativeHeal);

    // MACROS ====================
    std::cout << "\n>>> REGISTRO DE MACROS" << std::endl;

    // Macro 1: healandstatus
    std::list<std::pair<std::string, std::list<std::string>>> macro1;
    macro1.push_back({"heal", {"20"}});
    macro1.push_back({"status", {}});
    center.registerMacro("healandstatus", macro1);
    std::cout << "  [OK] Macro 'healandstatus' registrado" << std::endl;

    // Macro 2: combat
    std::list<std::pair<std::string, std::list<std::string>>> macro2;
    macro2.push_back({"damage", {"30"}});
    macro2.push_back({"heal", {"10"}});
    macro2.push_back({"energy", {"-20"}});
    center.registerMacro("combat", macro2);
    std::cout << "  [OK] Macro 'combat' registrado" << std::endl;

    // Macro 3: fullreset
    std::list<std::pair<std::string, std::list<std::string>>> macro3;
    macro3.push_back({"reset", {}});
    macro3.push_back({"levelup", {}});
    macro3.push_back({"status", {}});
    center.registerMacro("fullreset", macro3);
    std::cout << "  [OK] Macro 'fullreset' registrado" << std::endl;

    std::cout << "\n>>> EJECUCION DE MACROS" << std::endl;
    center.executeMacro("healandstatus");
    center.executeMacro("combat");
    center.executeMacro("fullreset");

    // ELIMINACION DINAMICA ====================
    std::cout << "\n>>> ELIMINACION DE COMANDOS" << std::endl;
    center.removeCommand("energy");
    center.removeCommand("comando_inexistente");

    std::cout << "\nIntentando ejecutar comando eliminado:" << std::endl;
    std::list<std::string> energyArgs = {"10"};
    center.execute("energy", energyArgs);

    // HISTORIAL ====================
    center.printHistory();

    // ESTADO FINAL ====================
    std::cout << "\n=== ESTADO FINAL ===" << std::endl;
    player.printStatus();

    std::cout << "\n========================================" << std::endl;
    std::cout << "   Tarea completada exitosamente" << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
