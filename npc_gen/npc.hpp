#pragma once

using std::map;
using std::string;
using std::vector;

class NPC {
private:
    // Effective stats
    int eff_speed = 0;
    int eff_hp = 0;
    int eff_damage = 0;
    int eff_dodge = 0;
    int eff_attribute = 0;

public:
    string name;
    string description;
    string color;
    int speed = 0;
    int hp = 0;       // HP Stat
    int dam = 0;      // Attack Stat
    char cellsymbol = '.'; // What was at NPC’s tile before
    int roomid = -1;   // Room Location
    int rarity = 0;    // Probability of spawning
    int x = 0, y = 0;  // Grid position
    int alive = 1;

    // Inventory for holding items (0-9 slots)
    map<int, Item*> inventory = {
        {0, new Item()},
        {1, new Item()},
        {2, new Item()},
        {3, new Item()},
        {4, new Item()},
        {5, new Item()},
        {6, new Item()},
        {7, new Item()},
        {8, new Item()},
        {9, new Item()}
    };

    // Equipment for equipped items (a-l slots)
    // Equipment for equipped items (a-l slots)
    map<char, Item*> equipment = {
        {'a', new Item()}, // WEAPON
        {'b', new Item()}, // OFFHAND
        {'c', new Item()}, // RANGED
        {'d', new Item()}, // ARMOR
        {'e', new Item()}, // HELMET
        {'f', new Item()}, // CLOAK
        {'g', new Item()}, // GLOVES
        {'h', new Item()}, // BOOTS
        {'i', new Item()}, // AMULET
        {'j', new Item()}, // LIGHT
        {'k', new Item()}, // RING 1
        {'l', new Item()}  // RING 2
    };

    // Auxiliary Properties For Item Handling
    int weight = 0;
    int hit_bonus = 0;
    int damage_bonus = 0;
    int dodge_bonus = 0;
    int defense_bonus = 0;
    int speed_bonus = 0;
    int attribute_bonus = 0;
    int value = 0;
    int id = 0;
    
    // Method to update and calculate effective stats dynamically
    void updateEffectiveStats() {
        eff_speed = speed + speed_bonus - (weight / 10); // Weight decreases speed slightly
        eff_hp = hp + defense_bonus; // Defense bonus adds to HP
        eff_damage = dam + damage_bonus + hit_bonus; // Damage includes bonuses
        eff_dodge = dodge_bonus; // Dodge is directly affected by dodge bonus
        eff_attribute = attribute_bonus; // Attribute bonus is directly applied
    }

    void updateStats(string name, string description, string color, int speed, int hp, int dam, int roomid, int rarity) {
        this->name = name;
        this->description = description;
        this->color = color;
        this->speed = speed;
        this->hp = hp;
        this->dam = dam;
        this->roomid = roomid;
        this->rarity = rarity;
    }

    // Getters for effective stats
    int getEffectiveSpeed() const { return eff_speed; }
    int getEffectiveHP() const { return eff_hp; }
    int getEffectiveDamage() const { return eff_damage; }
    int getEffectiveDodge() const { return eff_dodge; }
    int getEffectiveAttribute() const { return eff_attribute; }

    // Setter for effective speed
    void setEffectiveSpeed(int eff_speed) {
        this->eff_speed = eff_speed;
    }

    // Setter for effective HP
    void setEffectiveHP(int eff_hp) {
        this->eff_hp = eff_hp;
    }

    // Setter for effective damage
    void setEffectiveDamage(int eff_damage) {
        this->eff_damage = eff_damage;
    }

    // Setter for effective dodge
    void setEffectiveDodge(int eff_dodge) {
        this->eff_dodge = eff_dodge;
    }

    // Setter for effective attribute
    void setEffectiveAttribute(int eff_attribute) {
        this->eff_attribute = eff_attribute;
    }

    // Add an item to the inventory
    bool pickupItem(int slot, Item& item) {
        if (!(inventory[slot]->is_default) && (inventory.size() >= 10 || inventory.count(slot)) ) {
            return false; // Inventory full or slot already occupied
        }

        // <------- UPDATE Item --------->
        inventory[slot] = &item;
        inventory[slot]->x = -1; // Set item position to NPC's current position
        inventory[slot]->y = -1;
        inventory[slot]->placed = false; // Mark item as not placed
        inventory[slot]->equipID = id; // Set equipID to NPC's ID
        
        // <------- UPDATE NPC --------->
        cellsymbol = inventory[slot]->cellsymbol; // Store original cell symbol

        return true;
    }

    void placeUpdate(Item* item, int x, int y) {
        item->x = x; // Set item position to NPC's current position
        item->y = y;
        item->placed = true; // Mark item as placed
        item->equipID = -2; // Reset equipID

        item->cellsymbol = cellsymbol; // Store original cell symbol
        Grid[y][x] = item->symbol; // Update grid with item symbol
        cellsymbol = item->symbol; // Restore original cell symbol
    }
    // Remove an item from the inventory
    bool dropItem(int slot, int x, int y) {
        if (inventory.count(slot) && !(inventory[slot]->is_default)) {
 
            placeUpdate(inventory[slot], x, y); // Place item in the world
            inventory.erase(slot);
            inventory[slot] = new Item(); // Create a new empty item in the inventory slot

            return true;
        }
        return false; // Slot is empty
    }

    // Equip an item from the inventory
    // Equip an item based on its type
    bool equipItem(Item& item, int slot) {
        char equipmentSlot = '\0';

        // Determine the appropriate equipment slot based on the item's type
        if (item.type == "WEAPON") {
            equipmentSlot = 'a';
        } else if (item.type == "OFFHAND") {
            equipmentSlot = 'b';
        } else if (item.type == "RANGED") {
            equipmentSlot = 'c';
        } else if (item.type == "ARMOR") {
            equipmentSlot = 'd';
        } else if (item.type == "HELMET") {
            equipmentSlot = 'e';
        } else if (item.type == "CLOAK") {
            equipmentSlot = 'f';
        } else if (item.type == "GLOVES") {
            equipmentSlot = 'g';
        } else if (item.type == "BOOTS") {
            equipmentSlot = 'h';
        } else if (item.type == "AMULET") {
            equipmentSlot = 'i';
        } else if (item.type == "LIGHT") {
            equipmentSlot = 'j';
        } else if (item.type == "RING") {
            // Assign to the first available ring slot
            if (equipment['k']->is_default) {
                equipmentSlot = 'k';
            } 
            else if (equipment['l']->is_default) {
                equipmentSlot = 'l';
            } 
            else {
                equipmentSlot = '\0';
                return false;
            }
        } else {
            return false; // Invalid item type
        }
        
        if (!(equipment[equipmentSlot]->is_default)) { 
            return false; // Slot is already occupied
        }

        // Take Item Out Of Inventory
        inventory.erase(slot); // Remove item from inventory
        inventory[slot] = new Item(); // Create a new empty item in the inventory slot

        // Equip the item
        equipment[equipmentSlot] = &item;

        // Update stats
        weight += item.weight;
        hit_bonus += item.hit_bonus;
        damage_bonus += item.damage_bonus;
        dodge_bonus += item.dodge_bonus;
        defense_bonus += item.defense_bonus;
        speed_bonus += item.speed_bonus;
        attribute_bonus += item.attribute_bonus;
        updateEffectiveStats(); // Update effective stats

        return true;
    }

        // Unequip an item
        // Unequip an item from the specified equipment slot
    bool unequipItem(char equipmentSlot) {
        // Ensure the equipment slot is valid and not empty
        if (!equipment.count(equipmentSlot) || !(equipment[equipmentSlot])) {
            return false; // Equipment slot is invalid or empty
        }
        else if (equipment[equipmentSlot]->is_default) {
            return false; // Equipment slot is empty
        }

        // Get the item from the equipment slot
        Item* item = equipment[equipmentSlot];

        // Attempt to insert the item into the first available inventory slot
        int item_inserted = 0;
        for (int i = 0; i < 10; ++i) {
            if (inventory[i]->name == "") {
                inventory.at(i) = item;
                item_inserted = 1;
                break;
            }
        }

        if (!item_inserted)  // Check if item was inserted into inventory
        {
            // <------- Place Item --------->

        }
        // Clear the equipment slot
        equipment[equipmentSlot] = new Item();

        // Update stats to remove the unequipped item's bonuses
        weight -= item->weight;
        hit_bonus -= item->hit_bonus;
        damage_bonus -= item->damage_bonus;
        dodge_bonus -= item->dodge_bonus;
        defense_bonus -= item->defense_bonus;
        speed_bonus -= item->speed_bonus;
        attribute_bonus -= item->attribute_bonus;
        updateEffectiveStats(); // Update effective stats

        return true;
    }

    // Print the inventory
    void printInventory() const {
        printf("Inventory:\n");
        for (const auto& [slot, item] : inventory) {
            printf("  Slot %d: %s\n", slot, item->name.c_str());
        }
    }

    // Full constructor
    NPC(const string& name,
        const string& description,
        const string& color,
        int speed,
        int hp,
        int dam,
        char symbol,
        int roomid,
        int rarity,
        int x,
        int y,
        int alive = 1,
        char cellsymbol = '.')
        : name(name), description(description), color(color),
          speed(speed), hp(hp), dam(dam), cellsymbol(cellsymbol), roomid(roomid), rarity(rarity),
          x(x), y(y), alive(alive) {}

    // Default constructor
    NPC() = default;
};