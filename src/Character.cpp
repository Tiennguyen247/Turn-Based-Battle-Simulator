#include "Character.h"

#include <algorithm>
#include <iostream>

Character::Character(const std::string &name, int maxHp, int attack, int defense, int maxMana)
    : name_(name),
      maxHp_(std::max(1, maxHp)),
      hp_(maxHp_),
      attack_(std::max(0, attack)),
      defense_(std::max(0, defense)),
      maxMana_(std::max(0, maxMana)),
      mana_(maxMana_),
      defending_(false) {}

const std::string &Character::getName() const { return name_; }

int Character::getHp() const
{
    return hp_;
}

int Character::getMaxHp() const
{
    return maxHp_;
}

int Character::getAttack() const
{
    return attack_;
}

int Character::getDefense() const
{
    return defense_;
}

int Character::getMana() const
{
    return mana_;
}

int Character::getMaxMana() const
{
    return maxMana_;
}

bool Character::isDefending() const
{
    return defending_;
}

bool Character::isAlive() const
{
    return hp_ > 0;
}

void Character::setDefending(bool defending)
{
    defending_ = defending;
}

void Character::takeDamage(int amount)
{
    if (amount <= 0)
    {
        return;
    }

    int effectiveAmount = defending_ ? amount / 2 : amount;
    hp_ = std::max(0, hp_ - effectiveAmount);
}

void Character::heal(int amount)
{
    if (amount <= 0 || !isAlive())
    {
        return;
    }

    hp_ = std::min(maxHp_, hp_ + amount);
}

bool Character::spendMana(int cost)
{
    if (cost <= 0)
    {
        return true;
    }

    if (mana_ < cost)
    {
        return false;
    }

    mana_ -= cost;
    return true;
}

void Character::restoreMana(int amount)
{
    if (amount <= 0)
    {
        return;
    }

    mana_ = std::min(maxMana_, mana_ + amount);
}

void Character::displayStatus() const
{
    std::cout << name_
              << " | HP: " << hp_ << "/" << maxHp_
              << " | Mana: " << mana_ << "/" << maxMana_
              << " | ATK: " << attack_
              << " | DEF: " << defense_;
    if (defending_)
    {
        std::cout << " [DEFENDING]";
    }
    std::cout << '\n';
}

Player::Player(const std::string &name, int maxHp, int attack, int defense, int maxMana, const std::string &specialSkillName, int specialSkillCost)
    : Character(name, maxHp, attack, defense, maxMana),
      specialSkillName_(specialSkillName),
      specialSkillCost_(std::max(0, specialSkillCost)) {}

const std::string &Player::getSpecialSkillName() const { return specialSkillName_; }

int Player::getSpecialSkillCost() const
{
    return specialSkillCost_;
}

bool Player::canUseSpecialSkill() const
{
    return mana_ >= specialSkillCost_;
}

Enemy::Enemy(const std::string &name, int maxHp, int attack, int defense, int maxMana, const std::string &specialSkillName, int specialSkillCost)
    : Character(name, maxHp, attack, defense, maxMana),
      specialSkillName_(specialSkillName),
      specialSkillCost_(std::max(0, specialSkillCost)) {}

const std::string &Enemy::getSpecialSkillName() const { return specialSkillName_; }
int Enemy::getSpecialSkillCost() const
{
    return specialSkillCost_;
}

bool Enemy::canUseSpecialSkill() const
{
    return mana_ >= specialSkillCost_;
}

CombatAction Enemy::chooseAction(int roll) const
{
    // Simple AI rules using a 1..100 roll:
    // - If low HP (<= 30% max HP), 40% chance to Defend.
    // - If enough mana for special skill, 35% chance to use Special Skill.
    // - Otherwise, Basic Attack.
    if (hp_ * 100 <= maxHp_ * 30 && roll <= 40)
    {
        return CombatAction::Defend;
    }
    if (canUseSpecialSkill() && roll > 65)
    {
        return CombatAction::SpecialSkill;
    }
    return CombatAction::BasicAttack;
}