// item.hpp
#pragma once

class Item {
    public:
        // Assignment Listed Properties
        std::string name;
        std::string desc;
        std::string type;
        std::string color;
        int weight, hit_bonus, damage_bonus, dodge_bonus, defense_bonus;
        int speed_bonus, attribute_bonus, value;
        bool artifact = false;
        int rarity;

        // Auxiliary Properties
        int x = -1, y = -1;
        int roomid;
        int itemID;
        int equipID = -2; // Associated Entity ID
        bool placed = false;
        int is_default = 1;
        char cellsymbol = ' '; // What was at NPC’s tile before
        char symbol = ' '; 

        // Default Constructor
        Item() {
            // Randomize properties
            this->name = "";
            this->desc = "A randomly generated item";

            // Randomize type
            std::vector<std::string> types = {
            "WEAPON", "OFFHAND", "RANGED", "ARMOR", "HELMET", "CLOAK", 
            "GLOVES", "BOOTS", "RING", "AMULET", "LIGHT", "SCROLL", 
            "BOOK", "FLASK", "GOLD", "AMMUNITION", "FOOD", "WAND", 
            "CONTAINER", "STACK"
            };
            this->type = types[rand() % types.size()];
            setSymbol(); // Set symbol based on type
            
            // Randomize other properties
            this->weight = rand() % 10 + 1;
            this->hit_bonus = rand() % 5 + 1;
            this->damage_bonus = rand() % 5 + 1;
            this->dodge_bonus = rand() % 5 + 1;
            this->defense_bonus = rand() % 5 + 1;
            this->speed_bonus = rand() % 5 + 1;
            this->attribute_bonus = rand() % 5 + 1;
            this->value = rand() % 100 + 1;
            this->artifact = (rand() % 2 == 0);
            this->rarity = rand() % 10 + 1;

            // Default auxiliary properties
            this->x = -1;
            this->y = -1;
            this->roomid = -1;
            this->itemID = -1;
            this->equipID = -2;
            this->placed = false;
            this->cellsymbol = ' ';
            this->is_default = 1; // Mark as default
        }

        // Room Based Constructor
        Item(Room* room, int iid, char Grid[GH][GW]) : Item() {
            // Override name and description
            this->name = "Item" + std::to_string(iid);
            this->desc = "A phantasmal item of shifting properties";

            // Assign Symbol
            int min_y = room->y2;
            int max_y = room->y1 - 1;
            int min_x = room->x1;
            int max_x = room->x2 - 1;

            while (Grid[this->y][this->x] != '.') {
            this->y = rand() % (max_y - min_y + 1) + min_y;
            this->x = rand() % (max_x - min_x + 1) + min_x;
            }  
        
            Grid[this->y][this->x] = symbol;
            
            // Assignment Portion
            this->itemID = iid;
            this->roomid = room->id;
            this->placed = true;
            this->is_default = 0; // Mark as not default
        }

        void InsertItem(Room* room, int iid, char Grid[GH][GW]) {
            // Assign Symbol
            int min_y = room->y2;
            int max_y = room->y1 - 1;
            int min_x = room->x1;
            int max_x = room->x2 - 1;

            while (Grid[this->y][this->x] != '.') {
                this->y = rand() % (max_y - min_y + 1) + min_y;
                this->x = rand() % (max_x - min_x + 1) + min_x;
            }  
            this->cellsymbol = Grid[this->y][this->x]; // Restore previous symbol
            Grid[this->y][this->x] = symbol;
            
            // Assignment Portion
            this->itemID = iid;
            this->roomid = room->id;
            this->placed = true;
            this->is_default = 0; // Mark as not default
        }

        Item& operator=(const Item& other) {
            if (this != &other) {

            // <----- Copy Item Attributes ----->
            this->name = other.name;
            this->desc = other.desc;
            this->type = other.type;
            this->color = other.color;
            this->weight = other.weight;
            this->hit_bonus = other.hit_bonus;
            this->damage_bonus = other.damage_bonus;
            this->dodge_bonus = other.dodge_bonus;
            this->defense_bonus = other.defense_bonus;
            this->speed_bonus = other.speed_bonus;
            this->attribute_bonus = other.attribute_bonus;
            this->value = other.value;
            this->artifact = other.artifact;
            this->rarity = other.rarity;

            // <----- Copy Auxiliary Properties ----->
            this->x = other.x;
            this->y = other.y;
            this->roomid = other.roomid;
            this->itemID = other.itemID;
            this->equipID = other.equipID;
            this->placed = other.placed;
            this->cellsymbol = other.cellsymbol;
            this->symbol = other.symbol;
            this->is_default = other.is_default; // Copy default status
            }
            return *this;
        }

        void setSymbol() {
            if (type == "WEAPON") symbol = '`';
            else if (type == "OFFHAND") symbol = ')';
            else if (type == "RANGED") symbol = '}';
            else if (type == "ARMOR") symbol = '[';
            else if (type == "HELMET") symbol = ']';
            else if (type == "CLOAK") symbol = '(';
            else if (type == "GLOVES") symbol = '{';
            else if (type == "BOOTS") symbol = '\\';
            else if (type == "RING") symbol = '=';
            else if (type == "AMULET") symbol = '"';
            else if (type == "LIGHT") symbol = '_';
            else if (type == "SCROLL") symbol = '~';
            else if (type == "BOOK") symbol = '?';
            else if (type == "FLASK") symbol = '!';
            else if (type == "GOLD") symbol = '$';
            else if (type == "AMMUNITION") symbol = '/';
            else if (type == "FOOD") symbol = ',';
            else if (type == "WAND") symbol = '-';
            else if (type == "CONTAINER") symbol = '%';
            else if (type == "STACK") symbol = '&';
            else symbol = '*'; // Default for invalid type
        }

        void print() const {
            std::cout << "Name: " << name << "\n";
            std::cout << "Description: " << desc << "\n";
            std::cout << "Type: " << type << "\n";
            std::cout << "Color: " << color << "\n";
            std::cout << "Weight: " << weight << "\n";
            std::cout << "Hit Bonus: " << hit_bonus << "\n";
            std::cout << "Damage Bonus: " << damage_bonus << "\n";
            std::cout << "Dodge Bonus: " << dodge_bonus << "\n";
            std::cout << "Defense Bonus: " << defense_bonus << "\n";
            std::cout << "Speed Bonus: " << speed_bonus << "\n";
            std::cout << "Attribute Bonus: " << attribute_bonus << "\n";
            std::cout << "Value: " << value << "\n";
            std::cout << "Artifact: " << (artifact ? "TRUE" : "FALSE") << "\n";
            std::cout << "Rarity: " << rarity << "\n";
            std::cout << "Position: (" << x << ", " << y << ")\n";
            std::cout << "Room ID: " << roomid << "\n";
            std::cout << "Item ID: " << itemID << "\n";
            std::cout << "Equipped ID: " << equipID << "\n";
            std::cout << "Placed: " << (placed ? "TRUE" : "FALSE") << "\n";
            std::cout << "Symbol: " << symbol << "\n";
        }

        static void printItems(const std::vector<Item>& items) {
            for (const auto& item : items) {
                item.print();
                std::cout << "-----------------------------\n";
            }
        }
};

struct ItemDescription {
    std::string name;
    std::string desc;
    std::string type;
    std::string color;
    Dice weight, hit_bonus, damage_bonus, dodge_bonus, defense_bonus;
    Dice speed_bonus, attribute_bonus, value;
    bool artifact = false;
    int rarity;

    static std::string trim(const std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    static std::vector<ItemDescription> parseFile(const std::string& filepath) {
        std::vector<ItemDescription> items;
        std::ifstream infile(filepath.c_str());
        if (!infile) {
            std::cerr << "Error opening item description file: " << filepath << std::endl;
            return items;
        }
        std::string line;
        if (!getline(infile, line) || trim(line) != "RLG327 OBJECT DESCRIPTION 1") {
            std::cerr << "Invalid item description file header" << std::endl;
            exit(1);
        }

        ItemDescription current;
        bool inObject = false;
        std::set<std::string> got;

        while (getline(infile, line)) {
            line = trim(line);
            if (line.empty()) continue;
            if (line == "BEGIN OBJECT") {
                inObject = true;
                current = ItemDescription();
                got.clear();
                continue;
            }
            if (line == "END") {
                if (got.size() == 14) items.push_back(current);
                else std::cerr << "Warning: Incomplete item definition, skipping." << std::endl;
                inObject = false;
                continue;
            }
            if (inObject) {
                std::istringstream iss(line);
                std::string keyword;
                iss >> keyword;
                std::string value;
                getline(iss, value);
                value = trim(value);

                if (keyword == "NAME")      { current.name = value; got.insert("NAME"); }
                else if (keyword == "DESC") {
                    std::ostringstream desc;
                    while (getline(infile, line)) {
                        if (trim(line) == ".") break;
                        desc << line << "\n";
                    }
                    current.desc = desc.str();
                    got.insert("DESC");
                }
                else if (keyword == "TYPE")       { current.type = value; got.insert("TYPE"); }
                else if (keyword == "COLOR")      { current.color = value; got.insert("COLOR"); }
                else if (keyword == "WEIGHT")     { current.weight = Dice::parse(value); got.insert("WEIGHT"); }
                else if (keyword == "HIT")        { current.hit_bonus = Dice::parse(value); got.insert("HIT"); }
                else if (keyword == "DAM")        { current.damage_bonus = Dice::parse(value); got.insert("DAM"); }
                else if (keyword == "DODGE")      { current.dodge_bonus = Dice::parse(value); got.insert("DODGE"); }
                else if (keyword == "DEF")        { current.defense_bonus = Dice::parse(value); got.insert("DEF"); }
                else if (keyword == "SPEED")      { current.speed_bonus = Dice::parse(value); got.insert("SPEED"); }
                else if (keyword == "ATTR")       { current.attribute_bonus = Dice::parse(value); got.insert("ATTR"); }
                else if (keyword == "VAL")        { current.value = Dice::parse(value); got.insert("VAL"); }
                else if (keyword == "ART")        { current.artifact = (value == "TRUE"); got.insert("ART"); }
                else if (keyword == "RRTY")       { current.rarity = std::stoi(value); got.insert("RRTY"); }
            }
        }
        return items;
    }

    Item generate() const {
        Item i;
        i.name = name;
        i.desc = desc;
        i.type = type;
        i.color = color;
        i.weight = weight.roll();
        i.hit_bonus = hit_bonus.roll();
        i.damage_bonus = damage_bonus.roll();
        i.dodge_bonus = dodge_bonus.roll();
        i.defense_bonus = defense_bonus.roll();
        i.speed_bonus = speed_bonus.roll();
        i.attribute_bonus = attribute_bonus.roll();
        i.value = value.roll();
        i.artifact = artifact;
        i.rarity = rarity;
        i.placed = false;
        i.setSymbol();
        return i;
    }

    void print() const {
        std::cout << "Name: " << name << "\n";
        std::cout << "Description: " << desc << "\n";
        std::cout << "Type: " << type << "\n";
        std::cout << "Color: " << color << "\n";
        std::cout << "Weight: " << weight.toString() << "\n";
        std::cout << "Hit Bonus: " << hit_bonus.toString() << "\n";
        std::cout << "Damage Bonus: " << damage_bonus.toString() << "\n";
        std::cout << "Dodge Bonus: " << dodge_bonus.toString() << "\n";
        std::cout << "Defense Bonus: " << defense_bonus.toString() << "\n";
        std::cout << "Speed Bonus: " << speed_bonus.toString() << "\n";
        std::cout << "Attribute Bonus: " << attribute_bonus.toString() << "\n";
        std::cout << "Value: " << value.toString() << "\n";
        std::cout << "Artifact: " << (artifact ? "TRUE" : "FALSE") << "\n";
        std::cout << "Rarity: " << rarity << "\n";
    }
};
