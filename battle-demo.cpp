// battle-demo.cpp
// CIS 5 in-class example. This program is demonstrated in class and is not submitted.
// Types: 0 = flame, 1 = tide, 2 = grove. A skill with type -1 has no element.

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

struct Skill {
  std::string name;
  int power;
  int type;
};

struct Creature {
  std::string name;
  int type;
  int hp;
  int maxHp;
  Skill skills[2];
};

void drawEmberkit() {
  std::cout << "      /\\_/\\     \n";
  std::cout << "     (  o.o )~   \n";
  std::cout << "     >  ^  <     \n";
  std::cout << "    /| |_| |\\    \n";
  std::cout << "   (_|     |_)~  \n";
  std::cout << "     u     u     \n";
}

void drawTidepup() {
  std::cout << "    __     __    \n";
  std::cout << "   /  \\___/  \\~  \n";
  std::cout << "  (    o o    )  \n";
  std::cout << "   \\    w    /   \n";
  std::cout << "   /|       |\\   \n";
  std::cout << "  (_|       |_)  \n";
  std::cout << "   ~         ~   \n";
}

void drawMossbit() {
  std::cout << "     n     n     \n";
  std::cout << "    / \\___/ \\    \n";
  std::cout << "   (    o o   )  \n";
  std::cout << "    )   v    (   \n";
  std::cout << "   (   ___   )   \n";
  std::cout << "    | |   | |    \n";
  std::cout << "    \" \"   \" \"    \n";
}

void drawFainted() {
  std::cout << "     _______     \n";
  std::cout << "    /       \\    \n";
  std::cout << "   |   x   x |   \n";
  std::cout << "    \\   _   /    \n";
  std::cout << "     |     |     \n";
  std::cout << "    _|     |_    \n";
}

void drawCreature(const Creature& c) {
  if (c.hp <= 0) {
    drawFainted();
    return;
  }
  if (c.type == 0) drawEmberkit();
  else if (c.type == 1) drawTidepup();
  else drawMossbit();
}

std::string typeName(int type) {
  if (type == 0) return "Flame";
  if (type == 1) return "Tide";
  if (type == 2) return "Grove";
  return "Plain";
}

double typeFactor(int attack, int defend) {
  if (attack < 0 || attack == defend) return 1.0;
  bool advantage = (attack == 0 && defend == 2) ||
                   (attack == 2 && defend == 1) ||
                   (attack == 1 && defend == 0);
  if (advantage) return 2.0;
  return 0.5;
}

std::string factorWord(double factor) {
  if (factor > 1.0) return "advantage";
  if (factor < 1.0) return "disadvantage";
  return "neutral";
}

int rollDamage(int power, double factor) {
  int swing = (std::rand() % 3) - 1;
  int rolled = power + swing;
  if (std::rand() % 4 == 0) rolled = rolled * 2;
  int damage = static_cast<int>(rolled * factor);
  if (damage < 1) damage = 1;
  return damage;
}

void printHp(const Creature& c) {
  int filled = 0;
  if (c.maxHp > 0 && c.hp > 0) {
    filled = (c.hp * 10) / c.maxHp;
    if (filled < 1) filled = 1;
    if (filled > 10) filled = 10;
  }
  std::cout << std::left << std::setw(10) << c.name << " [";
  for (int i = 0; i < 10; i++) {
    if (i < filled) std::cout << '#';
    else std::cout << '-';
  }
  std::cout << "] " << std::right << std::setw(3) << c.hp
            << "/" << c.maxHp << "\n";
}

void printLog(const Creature& attacker, const Skill& move, int damage, double factor) {
  std::cout << std::left << std::setw(10) << attacker.name
            << std::left << std::setw(8) << move.name
            << std::right << std::setw(3) << damage << "  "
            << std::left << factorWord(factor)
            << "  " << std::fixed << std::setprecision(1) << factor
            << "\n";
}

void writeLog(std::ofstream& out, const Creature& attacker, const Skill& move,
              int damage, double factor) {
  out << std::left << std::setw(10) << attacker.name
      << std::left << std::setw(8) << move.name
      << std::right << std::setw(3) << damage << "  "
      << factorWord(factor) << "\n";
}

struct Hit {
  int damage;
  double factor;
};

Hit strike(Creature& defender, const Skill& move, int* hitCount) {
  Hit hit;
  hit.factor = typeFactor(move.type, defender.type);
  hit.damage = rollDamage(move.power, hit.factor);
  defender.hp = defender.hp - hit.damage;
  if (defender.hp < 0) defender.hp = 0;
  if (hitCount != nullptr) *hitCount = *hitCount + 1;
  return hit;
}

int askSkill() {
  std::string line;
  while (true) {
    std::cout << "Skill 1 or 2: ";
    if (!std::getline(std::cin, line)) return 1;
    if (line.size() == 1 && std::isdigit(static_cast<unsigned char>(line[0]))) {
      if (line[0] == '1' || line[0] == '2') return line[0] - '0';
    }
    std::cout << "Type 1 or 2.\n";
  }
}

void showPair(const Creature& a, const Creature& b) {
  drawCreature(a);
  printHp(a);
  std::cout << "\n";
  drawCreature(b);
  printHp(b);
}

int main() {
  std::srand(static_cast<unsigned>(std::time(nullptr)));

  Creature roster[3];
  roster[0] = {"Emberkit", 0, 30, 30, {{"Spark", 8, 0}, {"Tackle", 6, -1}}};
  roster[1] = {"Tidepup", 1, 30, 30, {{"Splash", 8, 1}, {"Tackle", 6, -1}}};
  roster[2] = {"Mossbit", 2, 30, 30, {{"Vine", 8, 2}, {"Tackle", 6, -1}}};

  Creature* player = &roster[0];
  Creature* foe = &roster[2];
  int hits = 0;
  int* hitCount = &hits;

  std::cout << "In-class demo. Not the assignment.\n";
  std::cout << player->name << " (" << typeName(player->type) << ") vs "
            << foe->name << " (" << typeName(foe->type) << ")\n";
  std::cout << "Flame beats Grove. Grove beats Tide. Tide beats Flame.\n";
  std::cout << "On the bench:\n";
  drawTidepup();
  printHp(roster[1]);
  std::cout << "\n";

  std::ofstream log("battle-log.txt");
  if (!log.is_open()) {
    std::cout << "Could not open battle-log.txt\n";
    return 1;
  }

  int turn = 1;
  while (player->hp > 0 && foe->hp > 0) {
    std::cout << "Turn " << std::right << std::setfill('0') << std::setw(2) << turn
              << std::setfill(' ') << "\n";
    showPair(*player, *foe);
    std::cout << "1 " << player->skills[0].name
              << "   2 " << player->skills[1].name << "\n";

    int choice = askSkill();
    const Skill& mine = player->skills[choice - 1];
    const Skill& theirs = foe->skills[std::rand() % 2];

    std::cout << "\n";
    Hit mineHit = strike(*foe, mine, hitCount);
    printLog(*player, mine, mineHit.damage, mineHit.factor);
    writeLog(log, *player, mine, mineHit.damage, mineHit.factor);

    if (foe->hp > 0) {
      Hit foeHit = strike(*player, theirs, hitCount);
      printLog(*foe, theirs, foeHit.damage, foeHit.factor);
      writeLog(log, *foe, theirs, foeHit.damage, foeHit.factor);
    }
    std::cout << "\n";
    turn = turn + 1;
  }

  showPair(*player, *foe);
  if (player->hp > 0) std::cout << player->name << " wins.\n";
  else std::cout << foe->name << " wins.\n";
  std::cout << "Hits thrown: " << hits << "\n";

  log.close();
  return 0;
}
