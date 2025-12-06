#include "../include/factory.h"
#include "../include/NPC.h"
#include <fstream>


std::shared_ptr<NPC> NPC_factory_create::create_npc(const NPCtype& type,const std::string& name,unsigned int x,unsigned int y) {
    switch (type) {
        case NPCtype::Elf:
            return std::make_shared<Elf>(name, x, y);

        case NPCtype::Druid:
            return std::make_shared<Druid>(name, x, y);

        case NPCtype::Knight:
            return std::make_shared<Knight>(name, x, y);

        default:
            throw std::runtime_error("Unknown NPC type in create_npc()");
    }
}

NPCtype NPCTypeParser::parse(const std::string& s) {
    if (s == "Elf")    return NPCtype::Elf;
    if (s == "Druid")  return NPCtype::Druid;
    if (s == "Knight") return NPCtype::Knight;
    throw std::runtime_error("Unknown NPC type: " + s);
}

std::vector<std::shared_ptr<NPC>>
NPCFactory_with_file::load_from_file(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open())
        throw std::runtime_error("Cannot open file: " + filename);

    std::vector<std::shared_ptr<NPC>> result;
    std::string typeStr, name;
    unsigned int x, y;

    while (fin >> typeStr >> name >> x >> y) {
        NPCtype type = NPCTypeParser::parse(typeStr);
        result.push_back(
            NPC_factory_create::create_npc(type, name, x, y)
        );
    }

    return result;
}
