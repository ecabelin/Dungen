class Monster : public NPC {
    public:
        const char* symbank = "0123456789abcdef";
        int rx = 0;
        int ry = 0;
        int mid;
        // EB TN TP IN 
        // Erratic Tunneling Teleporting Intelligent Pass Pickup Deestroy Unique Boss
        int traits[9]; // EB TN TP IN | PS PI DE UN BO
        char symbol = symbank[traits[3] + 2 * traits[2] + 4 * traits[1] + 8 * traits[0]];
    
        Monster() = default; // Add default constructor.

        // Room-based constructor
        Monster(Room* room, int mid, char Grid[GH][GW]) {
            // Initialize Traits
            for (int i = 0; i < 8; ++i) this->traits[i] = rand() % 2;
            
            // Assign Symbol
            // Deliberate Placement Based On Room & Place Monster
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
            this->mid = mid;
            this->id = this->mid;
            this->speed = 5 + rand() % 16;
            this->rx = 0;
            this->ry = 0;
            this->roomid = room->id;
            this->alive = 1;
        }

        void ReinitializeMonster(Room* room, int mid, char Grid[GH][GW]) {

            // Initialize Traits
            //printf("Hello World!!\n");
            for (int i = 0; i < 8; ++i) this->traits[i] = rand() % 2;
            this->symbol = symbank[traits[3] + 2 * traits[2] + 4 * traits[1] + 8 * traits[0]];  
            
            // Assign Symbol
            //printf("Hello World!!\n");
            // Deliberate Placement Based On Room & Place Monster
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
            this->mid = mid;
            this->id = this->mid;
            this->speed = 5 + rand() % 16;
            this->rx = 0;
            this->ry = 0;
            this->roomid = room->id;
            this->alive = 1;
        }

        void InsertMonster(Room* room, int mid, char Grid[GH][GW]) {
            // Assign Symbol
            //printf("Hello World!!\n");
            // Deliberate Placement Based On Room & Place Monster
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
            this->mid = mid;
            this->id = this->mid;
            this->rx = 0;
            this->ry = 0;
            this->roomid = room->id;
            this->alive = 1;
        }

        Monster& operator=(const Monster& other) {
            if (this != &other) {

                // <----- Copy NPC Attributes ----->
                this->name = other.name;
                this->description = other.description;
                this->color = other.color;
                this->speed = other.speed;
                this->hp = other.hp;
                this->dam = other.dam;
                this->cellsymbol = other.cellsymbol;  
                this->roomid = other.roomid;
                this->rarity = other.rarity;
                this->x = other.x;
                this->y = other.y;
                this->alive = other.alive;

                // <----- Copy Monster Attributes ----->
                this->rx = other.rx;
                this->ry = other.ry;
                
                // ID CHANGE LATER
                this->mid = other.mid;
                this->id = this->mid;
                for (int i = 0; i < 9; ++i) this->traits[i] = other.traits[i];
                this->symbol = other.symbol;

                // Copy Effective Stats
                this->setEffectiveSpeed(other.getEffectiveSpeed());
                this->setEffectiveHP(other.getEffectiveHP());
                this->setEffectiveDamage(other.getEffectiveDamage());
                this->setEffectiveDodge(other.getEffectiveDodge());
                this->setEffectiveAttribute(other.getEffectiveAttribute());
            }
            return *this;
        }
    
        void moveMonster(int nx, int ny) {
            x = nx;
            y = ny;
        }
    
        int losMonster(Player* player1, Cell celllog[GH][GW]) {
            if (roomid == player1->roomid && roomid != -1) {
                rx = player1->x;
                ry = player1->y;
                return 1;
            }
            if (x == player1->x && y == player1->y) {
                rx = player1->x;
                ry = player1->y;
                return 2;
            }
    
            // Bresenham’s line algorithm for LoS
            int x1 = x, y1 = y;
            int x2 = player1->x, y2 = player1->y;
            int dx = abs(x2 - x1), dy = abs(y2 - y1);
            int sx = (x1 < x2) ? 1 : -1;
            int sy = (y1 < y2) ? 1 : -1;
            int err = dx - dy;
    
            while (true) {
                if (celllog[y1][x1].hardness != 0) return 0;
                if (x1 == x2 && y1 == y2) break;
    
                int e2 = err * 2;
                if (e2 > -dy) { err -= dy; x1 += sx; }
                if (e2 < dx)  { err += dx; y1 += sy; }
            }
    
            rx = player1->x;
            ry = player1->y;
            return 1;
        }
    
};

void printMonsterN(const Monster& monster) {
    printf("\nMonster Details:\n");

    printf("Coordinates: (x = %d, y = %d) | In Room %d\n", monster.x, monster.y, monster.roomid);
    printf("Last Registered Player Coordinates: (x = %d, y = %d)\n", monster.rx, monster.ry);
    printf("Traits: EB: %d TN: %d TP: %d IN: %d | Speed: %d | Alive: %d | Monster Id: %d\n",
           monster.traits[0], monster.traits[1], monster.traits[2], monster.traits[3],
           monster.speed, monster.alive, monster.mid);
}

void printMonster(std::vector<Monster>& monsterlog, int i) {
    printf("\nMonster Details %d: %c\n", i, monsterlog[i].symbol);
    printf("Coordinates: (x = %d, y = %d) | In Room %d\n", monsterlog[i].x, monsterlog[i].y, monsterlog[i].roomid);
    printf("Last Registered Player Coordinates: (x = %d, y = %d)\n", monsterlog[i].rx, monsterlog[i].ry);
    printf("Traits: EB: %d TN: %d TP: %d IN: %d | PS: %d PI: %d DE: %d UN: %d BO: %d | Speed: %d | Alive: %d | Monster Id: %d\n",
           monsterlog[i].traits[0], monsterlog[i].traits[1], monsterlog[i].traits[2], monsterlog[i].traits[3],
           monsterlog[i].traits[4], monsterlog[i].traits[5], monsterlog[i].traits[6], monsterlog[i].traits[7], monsterlog[i].traits[8],
           monsterlog[i].speed, monsterlog[i].alive, monsterlog[i].mid);

    std::cout << "Name: " << monsterlog[i].name 
              << " | Color: " << monsterlog[i].color 
              << " | Speed: " << monsterlog[i].speed 
              << " | HP: " << monsterlog[i].hp 
              << " | Damage: " << monsterlog[i].dam 
              << " | Rarity: " << monsterlog[i].rarity 
              << " | Effective Stats: " 
              << "Speed: " << monsterlog[i].getEffectiveSpeed() 
              << ", HP: " << monsterlog[i].getEffectiveHP() 
              << ", Damage: " << monsterlog[i].getEffectiveDamage() 
              << ", Dodge: " << monsterlog[i].getEffectiveDodge() 
              << ", Attribute: " << monsterlog[i].getEffectiveAttribute() 
              << std::endl;
}

void printMonsters(std::vector<Monster>& monsterlog, int monster_count) {
    for (int i = 0; i < monster_count; ++i)
        printMonster(monsterlog, i);
}

struct MonsterDescription {
    string name;
    string desc;
    char symbol;
    std::vector<std::string> colors;
    Dice speed, hp, damage;
    int traits[9]; // EB TN TP IN | PS PI DE UN BO
    int rarity;

    // Utility: Trim whitespace.
    static std::string trim(const std::string &s)
    {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos)
            return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    static std::vector<MonsterDescription> parseFile(const std::string& filepath) {
        std::vector<MonsterDescription> monsters;
        std::ifstream infile(filepath.c_str());
        if (!infile) {
            std::cerr << "Error opening monster description file: " << filepath << std::endl;
            return monsters;
        }
        std::string line;
        // Check header line.
        if (!getline(infile, line))
            return monsters;
        if (trim(line) != "RLG327 MONSTER DESCRIPTION 1") {
            std::cerr << "Invalid monster description file header" << std::endl;
            exit(1);
        }

        MonsterDescription current;
        bool inMonster = false;
        // Flags for required fields.
        bool gotName = false, gotDesc = false, gotSymb = false, gotColor = false,
             gotSpeed = false, gotDam = false, gotHP = false, gotRrty = false, gotAbil = false;

        while (getline(infile, line)) {
            line = trim(line);
            printf("Line: %s\n", line.c_str());
            if (line.empty())
                continue;
            if (line == "BEGIN MONSTER") {
                inMonster = true;
                current = MonsterDescription();
                gotName = gotDesc = gotSymb = gotColor = gotSpeed = gotDam = gotHP = gotRrty = gotAbil = false;
                continue;
            }
            if (line == "END") {
                if (gotName && gotDesc && gotSymb && gotColor && gotSpeed &&
                    gotDam && gotHP && gotRrty && gotAbil) {
                    monsters.push_back(current);
                } else {
                    std::cerr << "Warning: Incomplete monster definition, skipping." << std::endl;
                }
                inMonster = false;
                continue;
            }
            if (inMonster) {
                std::istringstream iss(line);
                std::string keyword;
                iss >> keyword;
                if (keyword == "NAME") {
                    if (gotName) continue;
                    std::string value;
                    getline(iss, value);
                    current.name = trim(value);
                    gotName = true;
                    std::cout << "Parsed NAME: " << current.name << std::endl;
                } else if (keyword == "DESC") {
                    if (gotDesc) continue;
                    std::string desc;
                    while (getline(infile, line)) {
                        if (trim(line) == ".")
                            break;
                        desc += line + "\n";
                    }
                    current.desc = desc;
                    gotDesc = true;
                    std::cout << "Parsed DESC: " << current.desc << std::endl;
                } else if (keyword == "SYMB") {
                    if (gotSymb) continue;
                    std::string value;
                    getline(iss, value);
                    value = trim(value);
                    current.symbol = value.empty() ? ' ' : value[0];
                    gotSymb = true;
                    std::cout << "Parsed SYMB: " << current.symbol << std::endl;
                } else if (keyword == "COLOR") {
                    if (gotColor) continue;
                    std::string value;
                    getline(iss, value);
                    current.colors.push_back(trim(value));
                    gotColor = true;
                    std::cout << "Parsed COLOR: " << current.colors.back() << std::endl;
                } else if (keyword == "SPEED") {
                    if (gotSpeed) continue;
                    std::string value;
                    getline(iss, value);
                    value = trim(value);
                    current.speed = Dice::parse(value);
                    gotSpeed = true;
                    std::cout << "Parsed SPEED: " << current.speed.toString() << std::endl;
                } else if (keyword == "DAM") {
                    if (gotDam) continue;
                    std::string value;
                    getline(iss, value);
                    value = trim(value);
                    current.damage = Dice::parse(value);
                    gotDam = true;
                    std::cout << "Parsed DAM: " << current.damage.toString() << std::endl;
                } else if (keyword == "HP") {
                    if (gotHP) continue;
                    std::string value;
                    getline(iss, value);
                    value = trim(value);
                    current.hp = Dice::parse(value);
                    gotHP = true;
                    std::cout << "Parsed HP: " << current.hp.toString() << std::endl;
                } else if (keyword == "RRTY") {
                    if (gotRrty) continue;
                    std::string value;
                    getline(iss, value);
                    value = trim(value);
                    current.rarity = std::stoi(value);
                    gotRrty = true;
                    std::cout << "Parsed RRTY: " << current.rarity << std::endl;
                } else if (keyword == "ABIL") {
                    if (gotAbil) continue;
                    std::string abilitiesLine;
                    getline(iss, abilitiesLine);
                    std::istringstream abilStream(abilitiesLine);
                    std::string ability;
                    while (abilStream >> ability) {
                        std::cout << "Parsed ABIL: " << ability << std::endl;
                        // Map ABIL to traits: EB TN TP IN PS PI DE UN BO
                        if (ability == "ERRATIC") {
                            current.traits[0] = 1;
                        } else if (ability == "TUNNEL") {
                            current.traits[1] = 1;
                        } else if (ability == "TELE") {
                            current.traits[2] = 1;
                        } else if (ability == "SMART") {
                            current.traits[3] = 1;
                        } else if (ability == "PASS") {
                            current.traits[4] = 1;
                        } else if (ability == "PICKUP") {
                            current.traits[5] = 1;
                        } else if (ability == "DESTROY") {
                            current.traits[6] = 1;
                        } else if (ability == "UNIQ") {
                            current.traits[7] = 1;
                        } else if (ability == "BOSS") {
                            current.traits[8] = 1;
                        }
                    }
                    gotAbil = true;
                }

            }
        }
        return monsters;
    }

    Monster generate() const {
        Monster m = Monster();
        m.name = name;
        m.description = desc;
        m.symbol = symbol;
        m.color = colors.empty() ? "WHITE" : colors[rand() % colors.size()];
        m.speed = speed.roll();
        m.hp = hp.roll();
        m.dam = damage.roll();
        m.rarity = rarity;
        m.alive = true;
        m.x = m.y = -1;
        m.roomid = -1;
        for (int i = 0; i < 9; ++i) m.traits[i] = traits[i];
        m.updateEffectiveStats();
        // Map ABIL to traits: EB TN TP IN PS PI DE UN BO
        // ABILITIES 
        // std::map<std::string, int> abilityIndex = {
        //     {"ERRATIC", 0}, {"TUNNEL", 1}, {"TELE", 2}, {"SMART", 3},
        //     {"PASS", 4}, {"PICKUP", 5}, {"DESTROY", 6}, {"UNIQ", 7}, {"BOSS", 8}
        // };
        // for (const auto& ab : abilities) {
        //     auto it = abilityIndex.find(ab);
        //     if (it != abilityIndex.end() && it->second < 6)
        //         m.traits[it->second] = 1;
        // }

        //m.symbol = m.symbank[m.traits[3] + 2 * m.traits[2] + 4 * m.traits[1] + 8 * m.traits[0]];

        return m;
    }

    void print() const {
        std::cout << name << "\n" << desc << symbol << "\n";
        for (const auto& c : colors) std::cout << c << " ";
        std::cout << "\n" << speed.toString() << "\n";
        std::cout << "\n" << hp.toString() << "\n" << damage.toString() << "\n" << rarity << "\n\n";
    }
};
