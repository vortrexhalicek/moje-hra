#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ================= STATUS EFEKTY =================

struct StatusEffect {
    bool poisoned = false;
    int poisonTurns = 0;

    bool stunned = false;
    int stunTurns = 0;

    bool blinded = false;
    int blindTurns = 0;
};

// ================= PLAYER =================

struct Player {
    string className;

    int maxHP;
    int hp;

    int maxMana;
    int mana;

    int gold;

    int level;
    int xp;

    int attack;

    StatusEffect status;
};

// ================= MONSTER =================

struct Monster {
    string name;

    int hp;
    int attack;

    int xp;
    bool hasGold;

    StatusEffect status;
};

// ================= FUNKCE =================

void printStats(Player &p) {
    cout << "\n===== HRAC =====\n";
    cout << "Class: " << p.className << endl;
    cout << "HP: " << p.hp << "/" << p.maxHP << endl;
    cout << "Mana: " << p.mana << "/" << p.maxMana << endl;
    cout << "Attack: " << p.attack << endl;
    cout << "Gold: " << p.gold << endl;
    cout << "Level: " << p.level << endl;
    cout << "XP: " << p.xp << endl;
}

void levelUp(Player &p) {
    int needed = p.level * 10;

    if (p.xp >= needed) {
        p.level++;

        p.maxHP += 2;
        p.hp = p.maxHP;

        p.maxMana += 1;
        p.mana = p.maxMana;

        p.attack += 1;

        cout << "\n===== LEVEL UP =====\n";
        cout << "Nova uroven: " << p.level << endl;
        cout << "+2 HP\n";
        cout << "+1 Mana\n";
        cout << "+1 Attack\n";
    }
}

// ================= STATUS EFEKTY =================

void applyPoisonMonster(Monster &m) {
    if (m.status.poisoned) {
        m.hp -= 1;
        m.status.poisonTurns--;

        cout << m.name << " dostava 1 poison damage!\n";

        if (m.status.poisonTurns <= 0) {
            m.status.poisoned = false;
            cout << m.name << " uz neni otraven.\n";
        }
    }
}

void applyPoisonPlayer(Player &p) {
    if (p.status.poisoned) {
        p.hp -= 1;
        p.status.poisonTurns--;

        cout << "Dostavas 1 poison damage!\n";

        if (p.status.poisonTurns <= 0) {
            p.status.poisoned = false;
            cout << "Uz nejsi otraven.\n";
        }
    }
}

// ================= SCHOPNOSTI =================

void paladinAbilities(Player &p, vector<Monster> &enemies) {
    cout << "\n1) Svetlo (1 damage vsem) [2 mana]\n";
    cout << "2) Heal (+3 HP) [2 mana]\n";

    int c;
    cin >> c;

    if (c == 1 && p.mana >= 2) {
        p.mana -= 2;
        for (auto &e : enemies) {
            e.hp -= 1;
        }
        cout << "Pouzil jsi Svetlo!\n";
    }
    else if (c == 2 && p.mana >= 2) {
        p.mana -= 2;
        p.hp += 3;
        if (p.hp > p.maxHP) p.hp = p.maxHP;
        cout << "Vylecil ses o 3 HP!\n";
    }
}

void hunterAbilities(Player &p, vector<Monster> &enemies) {
    cout << "\n1) Double Shot (2x damage) [2 mana]\n";
    cout << "2) Blind Shot (oslepi monstrum) [2 mana]\n";

    int c;
    cin >> c;

    if (c == 1 && p.mana >= 2) {
        p.mana -= 2;
        enemies[0].hp -= (p.attack * 2);
        cout << "Double Shot!\n";
    }
    else if (c == 2 && p.mana >= 2) {
        p.mana -= 2;
        enemies[0].status.blinded = true;
        enemies[0].status.blindTurns = 2;
        cout << enemies[0].name << " je oslepen!\n";
    }
}

void mageAbilities(Player &p, vector<Monster> &enemies) {
    cout << "\n1) Fireball (5 damage) [3 mana]\n";
    cout << "2) Poison (3 kola poison) [2 mana]\n";
    cout << "3) Freeze (stun) [3 mana]\n";

    int c;
    cin >> c;

    if (c == 1 && p.mana >= 3) {
        p.mana -= 3;
        enemies[0].hp -= 5;
        cout << "FIREBALL!\n";
    }
    else if (c == 2 && p.mana >= 2) {
        p.mana -= 2;
        enemies[0].status.poisoned = true;
        enemies[0].status.poisonTurns = 3;
        cout << enemies[0].name << " byl otraven!\n";
    }
    else if (c == 3 && p.mana >= 3) {
        p.mana -= 3;
        enemies[0].status.stunned = true;
        enemies[0].status.stunTurns = 1;
        cout << enemies[0].name << " je omracen!\n";
    }
}

void warlockAbilities(Player &p, vector<Monster> &enemies) {
    cout << "\n1) Life Steal [2 mana]\n";
    cout << "2) Shadow Curse (poison + damage) [3 mana]\n";

    int c;
    cin >> c;

    if (c == 1 && p.mana >= 2) {
        p.mana -= 2;
        enemies[0].hp -= 3;
        p.hp += 2;
        if (p.hp > p.maxHP) p.hp = p.maxHP;
        cout << "Vysal jsi zivot!\n";
    }
    else if (c == 2 && p.mana >= 3) {
        p.mana -= 3;
        enemies[0].hp -= 2;
        enemies[0].status.poisoned = true;
        enemies[0].status.poisonTurns = 3;
        cout << "Shadow Curse!\n";
    }
}

// ================= COMBAT =================

bool fight(Player &p, vector<Monster> enemies) {
    cout << "\n===== SOUBOJ =====\n";

    while (p.hp > 0 && !enemies.empty()) {
        applyPoisonPlayer(p);

        for (auto &e : enemies) {
            applyPoisonMonster(e);
        }

        cout << "\nNepratele:\n";
        for (size_t i = 0; i < enemies.size(); i++) {
            cout << i + 1 << ") " << enemies[i].name << " HP: " << enemies[i].hp << endl;
        }

        cout << "\n1) Normal attack\n";
        cout << "2) Ability\n";

        int choice;
        cin >> choice;

        if (choice == 1) {
            enemies[0].hp -= p.attack;
            cout << "Utok za " << p.attack << endl;
        }
        else if (choice == 2) {
            if (p.className == "Paladin")       paladinAbilities(p, enemies);
            else if (p.className == "Lovec")    hunterAbilities(p, enemies);
            else if (p.className == "Mag")      mageAbilities(p, enemies);
            else if (p.className == "Warlock")  warlockAbilities(p, enemies);
        }

        // Odstraneni mrtvych monster
        for (size_t i = 0; i < enemies.size(); i++) {
            if (enemies[i].hp <= 0) {
                cout << enemies[i].name << " zemrel!\n";
                p.xp += enemies[i].xp;

                if (enemies[i].hasGold && rand() % 2 == 0) {
                    int g = rand() % 6 + 3;
                    p.gold += g;
                    cout << "Nasel jsi " << g << " gold!\n";
                }

                enemies.erase(enemies.begin() + i);
                i--;
            }
        }

        levelUp(p);

        // Tah monster
        for (auto &e : enemies) {
            if (e.status.stunned) {
                cout << e.name << " je omracen a preskakuje tah!\n";
                e.status.stunTurns--;
                if (e.status.stunTurns <= 0) e.status.stunned = false;
                continue;
            }

            if (e.status.blinded) {
                int hit = rand() % 100;
                if (hit < 50) {
                    cout << e.name << " minul utok!\n";
                    e.status.blindTurns--;
                    if (e.status.blindTurns <= 0) e.status.blinded = false;
                    continue;
                }
            }

            cout << e.name << " utoci za " << e.attack << endl;
            p.hp -= e.attack;
        }

        printStats(p);

        if (p.hp <= 0) {
            cout << "\nPROHRAL JSI!\n";
            return false;
        }
    }

    return true;
}

// ================= VESNICE =================

void village(Player &p) {
    cout << "\n===== VESNICE =====\n";
    cout << "1) Heal [3 gold]\n";
    cout << "2) Max HP +1 [5 gold]\n";
    cout << "3) Max Mana +1 [5 gold]\n";
    cout << "4) Attack +1 [6 gold]\n";

    int c;
    cin >> c;

    if (c == 1 && p.gold >= 3) {
        p.hp = p.maxHP;
        p.gold -= 3;
    }
    else if (c == 2 && p.gold >= 5) {
        p.maxHP++;
        p.gold -= 5;
    }
    else if (c == 3 && p.gold >= 5) {
        p.maxMana++;
        p.gold -= 5;
    }
    else if (c == 4 && p.gold >= 6) {
        p.attack++;
        p.gold -= 6;
    }
    else {
        cout << "Nemas dost gold!\n";
    }
}

// ================= CLASSY =================

Player chooseClass() {
    while (true) {
        cout << "\n===== CLASSY =====\n";
        cout << "1) Paladin\n";
        cout << "2) Lovec\n";
        cout << "3) Mag\n";
        cout << "4) Warlock\n";

        int c;
        cin >> c;

        Player p;

        if (c == 1)      p = {"Paladin", 7,7,5,5,5,1,0,3};
        else if (c == 2) p = {"Lovec", 6,6,5,5,5,1,0,4};
        else if (c == 3) p = {"Mag", 5,5,8,8,5,1,0,2};
        else if (c == 4) p = {"Warlock", 6,6,7,7,5,1,0,3};

        printStats(p);

        cout << "\nPotvrdit classu?\n";
        cout << "1 = ano\n";
        cout << "0 = ne\n";

        int confirm;
        cin >> confirm;

        if (confirm == 1)
            return p;
    }
}

// ================= SOUBOJ S HEXAROU =================

bool hexaraFight(Player &p) {
    int bossHP = 35;
    vector<string> usedSpells;
    string lastSpell = "";

    while (bossHP > 0 && p.hp > 0) {
        cout << "\n===== HEXARA =====\n";
        cout << "Hexara HP: " << bossHP << endl;

        cout << "\n1) Normal attack\n";
        cout << "2) Ability\n";

        int choice;
        cin >> choice;

        if (choice == 1) {
            bossHP -= p.attack;
        }
        else {
            Monster fakeBoss = {"Hexara", bossHP, 5, 0, false};
            vector<Monster> enemies = {fakeBoss};

            if (p.className == "Paladin")       paladinAbilities(p, enemies);
            else if (p.className == "Lovec")    hunterAbilities(p, enemies);
            else if (p.className == "Mag")      mageAbilities(p, enemies);
            else if (p.className == "Warlock")  warlockAbilities(p, enemies);

            bossHP = enemies[0].hp;
        }

        if (bossHP <= 0) {
            cout << "\nHexara byla porazena!\n";
            return true;
        }

        int spell = rand() % 6;
        string spellName;
        int damage = 0;

        switch (spell) {
            case 0:
                spellName = "Fireball";
                damage = 5;
                cout << "Hexara sesila Fireball!\n";
                break;
            case 1:
                spellName = "Led";
                damage = 4;
                cout << "Hexara sesila Led!\n";
                break;
            case 2:
                spellName = "Stin";
                damage = 5;
                cout << "Hexara sesila Stinovou magii!\n";
                break;
            case 3:
                spellName = "Vitr";
                damage = 3;
                cout << "Hexara sesila Vitr!\n";
                break;
            case 4:
                spellName = "Jed";
                damage = 2;
                p.status.poisoned = true;
                p.status.poisonTurns = 3;
                cout << "Hexara te otravila!\n";
                break;
            case 5:
                spellName = "Leceni";
                bossHP += 5;
                cout << "Hexara se vylecila o 5 HP!\n";
                break;
        }

        if (spellName == lastSpell && spellName != "Leceni") {
            cout << "KRITICKY ZASAH!\n";
            damage *= 2;
        }

        lastSpell = spellName;

        bool found = false;
        for (string s : usedSpells) {
            if (s == spellName) {
                found = true;
                break;
            }
        }

        if (!found)
            usedSpells.push_back(spellName);

        if (usedSpells.size() == 6) {
            cout << "\nHEXOVA SMRST!\n";
            cout << "Hexara pouzila vsech 6 kouzel!\n";
            p.hp -= 10;
            usedSpells.clear();
        }

        p.hp -= damage;
        applyPoisonPlayer(p);
        printStats(p);
    }

    return false;
}

// ================= MAIN =================

int main() {
    srand(time(0));

    Player player = chooseClass();

    Monster goblin = {"Goblin", 5, 2, 5, true};
    Monster troll = {"Troll", 8, 3, 8, true};
    Monster skeleton = {"Skeleton", 6, 2, 6, true};

    village(player);

    fight(player, {goblin});
    fight(player, {skeleton});
    fight(player, {goblin, goblin});

    cout << "\n===== MINI BOSS =====\n";
    fight(player, {troll});

    village(player);

    fight(player, {skeleton});
    fight(player, {goblin, skeleton});
    fight(player, {goblin, goblin});

    cout << "\n===== MINI BOSS =====\n";
    fight(player, {troll});

    village(player);

    fight(player, {goblin, goblin});
    fight(player, {skeleton, skeleton});
    fight(player, {goblin, skeleton, goblin});

    village(player);

    cout << "\n===== FINAL BOSS HEXARA =====\n";

    
    bool win = hexaraFight(player);

    if (win) {
        cout << "\nVYHRAL JSI CELOU HRU!\n";
    } else {
        cout << "\nGAME OVER!\n";
    }

    return 0;
}