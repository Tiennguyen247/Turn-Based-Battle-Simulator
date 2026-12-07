#include "Character.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <random>
#include <string>

namespace
{

    int calculateDamage(int attackerAttack,
                        int defenderDefense,
                        double multiplier,
                        std::mt19937 &rng)
    {
        const int scaledAttack = static_cast<int>(std::lround(attackerAttack * multiplier));
        const int baseDamage = scaledAttack - defenderDefense;
        if (baseDamage <= 0)
        {
            return 0;
        }

        std::uniform_int_distribution<int> varianceDist(-15, 15);
        const int variancePct = varianceDist(rng);
        const double factor = 1.0 + (static_cast<double>(variancePct) / 100.0);
        const int finalDamage = static_cast<int>(std::lround(baseDamage * factor));
        return (finalDamage < 0) ? 0 : finalDamage;
    }

    int readMenuChoice(int minVal, int maxVal)
    {
        while (true)
        {
            std::cout << "Choose action (" << minVal << "-" << maxVal << "): ";
            int choice = 0;
            if (std::cin >> choice && choice >= minVal && choice <= maxVal)
            {
                return choice;
            }

            std::cout << "Invalid input. Please enter a number from "
                      << minVal << " to " << maxVal << ".\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    void performAttack(Character &attacker,
                       Character &defender,
                       double multiplier,
                       const std::string &label,
                       std::mt19937 &rng)
    {
        const int hpBefore = defender.getHp();
        const int rawCalcDamage = calculateDamage(attacker.getAttack(),
                                                  defender.getDefense(),
                                                  multiplier,
                                                  rng);
        defender.takeDamage(rawCalcDamage);
        const int actualHpLost = hpBefore - defender.getHp();

        std::cout << attacker.getName() << " uses " << label << "! ";
        if (actualHpLost == 0)
        {
            std::cout << defender.getName() << " takes 0 damage.\n";
        }
        else
        {
            std::cout << defender.getName() << " takes " << actualHpLost << " damage";
            if (defender.isDefending())
            {
                std::cout << " (reduced by defense)";
            }
            std::cout << "!\n";
        }
    }

    void runBattle(std::mt19937 &rng)
    {
        Player player("Hero", 100, 18, 8, 45, "Flame Slash", 15);
        Enemy enemy("Goblin Raider", 85, 15, 6, 30, "Savage Cleave", 20);

        int turn = 1;
        int playerAttacks = 0;
        int playerSkills = 0;
        int playerDefends = 0;

        std::cout << "\n=== Battle Start: " << player.getName()
                  << " vs. " << enemy.getName() << " ===\n";

        while (player.isAlive() && enemy.isAlive())
        {
            std::cout << "\n--- Turn " << turn << " ---\n";
            player.displayStatus();
            enemy.displayStatus();

            // Start of player's turn: clear previous defend stance
            player.setDefending(false);

            bool actionCompleted = false;
            while (!actionCompleted)
            {
                std::cout << "\nActions:\n"
                          << "  1. Basic Attack (0 Mana, 1.0x ATK)\n"
                          << "  2. Defend (0 Mana, halves next incoming damage)\n"
                          << "  3. " << player.getSpecialSkillName()
                          << " (" << player.getSpecialSkillCost() << " Mana, 1.6x ATK)\n";

                const int choice = readMenuChoice(1, 3);
                const CombatAction action = static_cast<CombatAction>(choice);

                if (action == CombatAction::BasicAttack)
                {
                    performAttack(player, enemy, 1.0, "Basic Attack", rng);
                    ++playerAttacks;
                    actionCompleted = true;
                }
                else if (action == CombatAction::Defend)
                {
                    player.setDefending(true);
                    std::cout << player.getName() << " raises guard and prepares to defend!\n";
                    ++playerDefends;
                    actionCompleted = true;
                }
                else if (action == CombatAction::SpecialSkill)
                {
                    if (!player.canUseSpecialSkill())
                    {
                        std::cout << "Not enough mana for " << player.getSpecialSkillName()
                                  << " (" << player.getMana() << "/"
                                  << player.getSpecialSkillCost() << " Mana).\n";
                    }
                    else
                    {
                        player.spendMana(player.getSpecialSkillCost());
                        performAttack(player, enemy, 1.6, player.getSpecialSkillName(), rng);
                        ++playerSkills;
                        actionCompleted = true;
                    }
                }
            }

            if (!enemy.isAlive())
            {
                break;
            }

            // Start of enemy's turn: clear previous defend stance
            enemy.setDefending(false);

            std::uniform_int_distribution<int> aiRollDist(1, 100);
            const int roll = aiRollDist(rng);
            CombatAction enemyAction = enemy.chooseAction(roll);

            // Fallback to Basic Attack if AI rolled Special Skill without enough mana
            if (enemyAction == CombatAction::SpecialSkill && !enemy.canUseSpecialSkill())
            {
                enemyAction = CombatAction::BasicAttack;
            }

            std::cout << '\n';
            if (enemyAction == CombatAction::Defend)
            {
                enemy.setDefending(true);
                std::cout << enemy.getName() << " takes a defensive stance!\n";
            }
            else if (enemyAction == CombatAction::SpecialSkill)
            {
                enemy.spendMana(enemy.getSpecialSkillCost());
                performAttack(enemy, player, 1.5, enemy.getSpecialSkillName(), rng);
            }
            else
            {
                performAttack(enemy, player, 1.0, "Basic Attack", rng);
            }

            ++turn;
        }

        std::cout << "\n=== Battle Over ===\n";
        if (player.isAlive())
        {
            std::cout << "VICTORY! " << player.getName() << " defeated " << enemy.getName() << "!\n";
        }
        else
        {
            std::cout << "DEFEAT! " << player.getName() << " was defeated by " << enemy.getName() << ".\n";
        }

        std::cout << "\n--- Battle Summary ---\n"
                  << "Turns played: " << turn << '\n'
                  << "Basic Attacks: " << playerAttacks
                  << " | Special Skills: " << playerSkills
                  << " | Defends: " << playerDefends << '\n';
        player.displayStatus();
        enemy.displayStatus();
    }

    bool askPlayAgain()
    {
        while (true)
        {
            std::cout << "\nPlay another battle? (1 = Yes, 2 = Exit): ";
            int choice = 0;
            if (std::cin >> choice && (choice == 1 || choice == 2))
            {
                return choice == 1;
            }

            std::cout << "Invalid input. Please enter 1 for Yes or 2 for Exit.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

} // namespace

int main()
{
    std::random_device rd;
    std::mt19937 rng(rd());

    do
    {
        runBattle(rng);
    } while (askPlayAgain());

    std::cout << "Thanks for playing Turn-Based Battle Simulator!\n";
    return 0;
}