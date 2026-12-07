#pragma once

#include <string>

enum class CombatAction
{
    BasicAttack = 1,
    Defend = 2,
    SpecialSkill = 3
};

class Character
{
public:
    Character(const std::string &name, int maxHp, int attack, int defense, int maxMana);
    virtual ~Character() = default;

    const std::string &getName() const;
    int getHp() const;
    int getMaxHp() const;
    int getAttack() const;
    int getDefense() const;
    int getMana() const;
    int getMaxMana() const;
    bool isDefending() const;

    bool isAlive() const;
    void setDefending(bool defending);
    void takeDamage(int amount);
    void heal(int amount);
    bool spendMana(int cost);
    void restoreMana(int amount);
    void displayStatus() const;

protected:
    std::string name_;
    int maxHp_;
    int hp_;
    int attack_;
    int defense_;
    int maxMana_;
    int mana_;
    bool defending_;
};

class Player : public Character
{
public:
    Player(const std::string &name,
           int maxHp,
           int attack,
           int defense,
           int maxMana,
           const std::string &specialSkillName,
           int specialSkillCost);

    const std::string &getSpecialSkillName() const;
    int getSpecialSkillCost() const;
    bool canUseSpecialSkill() const;

private:
    std::string specialSkillName_;
    int specialSkillCost_;
};

class Enemy : public Character
{
public:
    Enemy(const std::string &name,
          int maxHp,
          int attack,
          int defense,
          int maxMana,
          const std::string &specialSkillName,
          int specialSkillCost);

    const std::string &getSpecialSkillName() const;
    int getSpecialSkillCost() const;
    bool canUseSpecialSkill() const;
    CombatAction chooseAction(int roll) const;

private:
    std::string specialSkillName_;
    int specialSkillCost_;
};