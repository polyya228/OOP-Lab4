#include "GameController.h"
#include "GameFacade.h"
#include "GameMediator.h"
#include "NeutralObject.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void executeAndLog(GameFacade& facade, const string& cmd) {
    cout << "\nВвод: " << cmd << endl;
    string result = facade.processInput(cmd);
    cout << result << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ИЗ ЛР1\n\n";
    {
        ForestFactory forestFactory;
        UmbralFactory umbralFactory;

        auto dwarf = forestFactory.createInfantry(1, 1);
        auto orc = umbralFactory.createInfantry(2, 1);
        auto dwarfClone = dwarf->clone();
        dwarfClone->setPosition(1, 2);

        cout << "(ЛР №1) Созданы юниты двух фракций: DwarfGuard (ID=" << dwarf->getId()
            << ") и OrcBerserker (ID=" << orc->getId() << ")." << endl;
        cout << "(ЛР №1) Клонирован DwarfGuard (ID=" << dwarfClone->getId()
            << ") на позицию (" << dwarfClone->getX() << "," << dwarfClone->getY() << ")." << endl;

        cout << "(ЛР №1) Полиморфная атака DwarfGuard -> OrcBerserker: HP орка до = "
            << orc->getHealthValue();
        dwarf->attack(*orc);
        cout << ", после = " << orc->getHealthValue() << endl;

        cout << "(ЛР №1) Мини-карта расстановки (D - Dwarf, O - Orc, . - пусто):" << endl;
        for (int y = 0; y < 4; ++y) {
            cout << "  ";
            for (int x = 0; x < 4; ++x) {
                if ((x == dwarf->getX() && y == dwarf->getY()) ||
                    (x == dwarfClone->getX() && y == dwarfClone->getY())) {
                    cout << "D ";
                }
                else if (x == orc->getX() && y == orc->getY()) {
                    cout << "O ";
                }
                else {
                    cout << ". ";
                }
            }
            cout << endl;
        }
    }

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ИЗ ЛР2\n\n";
    GameController legacyController;
    legacyController.run();

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР3" << endl;

    auto factory = make_unique<ForestFactory>();
    auto base = make_shared<Base>(1000, 10, 5, 500, factory.get(), 0, 0);
    auto map = make_shared<TerrainMap>(10, 10);

    map->addNeutralObject(make_shared<TreasureChest>(base.get()), 2, 2);
    map->setTerrain(6, 6, make_unique<Forest>());

    auto mediator = make_shared<GameMediator>(base, map);
    GameFacade facade(mediator);

    cout << "\nСценарий 1: База, создание юнитов и статистика" << endl;
    executeAndLog(facade, "create unit infantry at 5,5");
    executeAndLog(facade, "create unit archer at 6,6");
    executeAndLog(facade, "create unit mage at 4,5");
    executeAndLog(facade, "stats");

    cout << "\nСценарий 2: Перемещение, бой и лечение" << endl;
    executeAndLog(facade, "move unit 1 to 5,6");
    executeAndLog(facade, "attack unit 1 target 2"); 
    executeAndLog(facade, "heal unit 3 target 2");  
    executeAndLog(facade, "stats units");

    cout << "\nСценарий 3: Строительство, исследование и производство" << endl;
    executeAndLog(facade, "build barracks at 3,3");
    executeAndLog(facade, "research attack_upgrade");
    executeAndLog(facade, "produce infantry in 1");
    executeAndLog(facade, "stats buildings");

    cout << "\nСценарий 4: Сбор и распределение ресурсов" << endl;
    executeAndLog(facade, "collect unit 1 from 1");
    executeAndLog(facade, "distribute wood to barracks 50");
    executeAndLog(facade, "stats resources");

    cout << "\nПроверка обработки ошибок (без падения и порчи состояния)" << endl;
    executeAndLog(facade, "unknown command test");
    executeAndLog(facade, "move unit abc to 1,2");
    executeAndLog(facade, "create unit infantry at 5,6");
    executeAndLog(facade, "attack unit 1 target 999");
    executeAndLog(facade, "build aviary at 1,1");

    cout << "\nПроверка глубокого копирования (Этап 2)" << endl;
    {
        ForestFactory f;
        auto original = f.createInfantry(2, 2);
        auto copyUnit = original->clone(); 

        copyUnit->setPosition(8, 8);
        copyUnit->takeDamage(50);
        copyUnit->boostAttack(10);

        cout << "Оригинал: " << *original << endl;
        cout << "Копия: " << *copyUnit << endl;
    }

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР4 (ПОДСИСТЕМА ЛОГИРОВАНИЯ)" << endl;

    base->addResources(1000);
    {
        ofstream clearJson("game_log.json", ios::trunc);
        ofstream clearCsv("game_log.csv", ios::trunc);
    }

    cout << "\n[ЛР4] Сценарий 1: Логирование в консоль (формат text)" << endl;
    executeAndLog(facade, "set_logger console");
    executeAndLog(facade, "set_format text");
    executeAndLog(facade, "create unit infantry at 1,2");
    executeAndLog(facade, "move unit 5 to 2,2"); //находится сундук 
    executeAndLog(facade, "build magetower at 4,4");
    executeAndLog(facade, "attack unit 5 target 3");

    cout << "\n[ЛР4] Сценарий 2: Переключение в рантайме на файловый логгер и формат json" << endl;
    executeAndLog(facade, "set_format json");
    executeAndLog(facade, "set_logger file game_log.json");
    executeAndLog(facade, "create unit archer at 7,7");
    executeAndLog(facade, "move unit 6 to 7,8");
    executeAndLog(facade, "attack unit 6 target 3"); //добиваем мага
    executeAndLog(facade, "stats units");

    cout << "\n[ЛР4] Сценарий 3: Отключение логирования (NullLogger)" << endl;
    executeAndLog(facade, "set_logger null");
    executeAndLog(facade, "move unit 6 to 8,8");
    executeAndLog(facade, "attack unit 6 target 1");
    executeAndLog(facade, "unknown_cmd_during_null");
    cout << "Действия выполнены в режиме NullLogger — ни одна запись лога не выведена." << endl;

    cout << "\n[ЛР4] Сценарий 4: Обратное включение логирования (формат csv в файл) и проверка файлов" << endl;
    executeAndLog(facade, "set_format csv");
    executeAndLog(facade, "set_logger file game_log.csv");
    executeAndLog(facade, "create unit flying at 9,9");
    executeAndLog(facade, "build aviary at 8,1");
    executeAndLog(facade, "research armor_upgrade");

    executeAndLog(facade, "set_logger console");
    executeAndLog(facade, "set_format text");

    auto printFileContent = [](const string& filename) {
        cout << "\nСодержимое файла " << filename << endl << endl;
        ifstream ifs(filename);
        if (!ifs.is_open()) {
            cout << "Не удалось открыть файл " << filename << endl;
            return;
        }
        string line;
        while (getline(ifs, line)) {
            cout << line << endl;
        }
        cout << endl;
        };

    printFileContent("game_log.json");
    printFileContent("game_log.csv");

    cout << "\n\nИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' или 'exit')" << endl;

    string input;
    while (true) {
        cout << "\nВвод: ";
        if (!getline(cin, input)) break;
        if (input.empty()) continue;
        if (input == "exit" || input == "quit") {
            cout << "Завершение работы программы." << endl;
            break;
        }
        string response = facade.processInput(input);
        cout << response << endl;
    }

    return 0;
}