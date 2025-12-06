#include "include/dungeon.h"
#include "include/observer.h"
#include <iostream>
#include <limits>

class DungeonSimulator {
private:
    Dungeon dungeon;
    double battleDistance = 100.0;

public:
    void createNPC() {
        std::string typeStr, name;
        unsigned int x, y;
        NPCtype type;

        std::cout << "\n=== CREATE NPC ===" << std::endl;
        
        std::cout << "NPC type (Elf/Druid/Knight): ";
        std::cin >> typeStr;
        
        std::cout << "Name: ";
        std::cin >> name;
        
        std::cout << "X coordinate (0-500): ";
        std::cin >> x;
        
        std::cout << "Y coordinate (0-500): ";
        std::cin >> y;

        try {
            if (typeStr == "Elf") type = NPCtype::Elf;
            else if (typeStr == "Druid") type = NPCtype::Druid;
            else if (typeStr == "Knight") type = NPCtype::Knight;
            else {
                std::cout << "Invalid NPC type!" << std::endl;
                return;
            }
            
            dungeon.addNPC(type, name, x, y);
            std::cout << "NPC created successfully!" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    void displayNPCs() {
        std::cout << "\n=== ACTIVE NPCS ===" << std::endl;
        dungeon.print();
    }

    void runBattle() {
        std::cout << "\n=== BATTLE ===" << std::endl;
        std::cout << "Using battle distance: " << battleDistance << std::endl;
        dungeon.battle(battleDistance);
        std::cout << "Battle completed!" << std::endl;
    }

    void setBattleDistance() {
        std::cout << "\n=== SET BATTLE DISTANCE ===" << std::endl;
        std::cout << "Current distance: " << battleDistance << std::endl;
        std::cout << "New distance: ";
        std::cin >> battleDistance;
        std::cout << "Distance set to: " << battleDistance << std::endl;
    }

    void loadFromFile() {
        std::string filename;
        std::cout << "\n=== LOAD FROM FILE ===" << std::endl;
        std::cout << "Filename: ";
        std::cin >> filename;
        
        try {
            dungeon.load(filename);
            std::cout << "Loaded successfully!" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error loading: " << e.what() << std::endl;
        }
    }

    void saveToFile() {
        std::string filename;
        std::cout << "\n=== SAVE TO FILE ===" << std::endl;
        std::cout << "Filename: ";
        std::cin >> filename;
        
        try {
            dungeon.save(filename);
            std::cout << "Saved successfully!" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error saving: " << e.what() << std::endl;
        }
    }

    void setupObservers() {
        dungeon.addObserver(std::make_shared<ConsoleObserver>());
        dungeon.addObserver(std::make_shared<FileObserver>("battle_log.txt"));
        
        std::cout << "Observers configured!" << std::endl;
    }

    void run() {
        int choice;
        
        setupObservers();
        
        do {
            std::cout << "\n=== DUNGEON SIMULATOR ===" << std::endl;
            std::cout << "1. Create NPC" << std::endl;
            std::cout << "2. Display NPCs" << std::endl;
            std::cout << "3. Load from file" << std::endl;
            std::cout << "4. Save to file" << std::endl;
            std::cout << "5. Run battle" << std::endl;
            std::cout << "6. Set battle distance" << std::endl;
            std::cout << "0. Exit" << std::endl;
            std::cout << "Choice: ";
            
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    createNPC();
                    break;
                case 2:
                    displayNPCs();
                    break;
                case 3:
                    loadFromFile();
                    break;
                case 4:
                    saveToFile();
                    break;
                case 5:
                    runBattle();
                    break;
                case 6:
                    setBattleDistance();
                    break;
                case 0:
                    std::cout << "Exiting..." << std::endl;
                    break;
                default:
                    std::cout << "Invalid choice!" << std::endl;
                    break;
            }
            
            // Clear input buffer
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            
        } while (choice != 0);
    }
};

int main() {
    std::cout << "=== DUNGEON SIMULATOR ===" << std::endl;
    
    try {
        DungeonSimulator simulator;
        simulator.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}