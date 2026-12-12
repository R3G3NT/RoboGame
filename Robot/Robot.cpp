#include "Robot.h"
#include "IAbility.h"
#include "Abilities.h"
#include "Engine/Config.h"
#include "IStatus.h"
#include "Statuses.h"
#include <algorithm>
#include <stdexcept>

Robot::Robot(std::string name, Type type, int hp, int attack, int energy, int speed)
    : name(name), type(type), hp(hp), max_hp(hp), attack_power(attack),
      energy(energy), max_energy(energy), exp(0), exp_for_next_rank(50), speed(speed), max_speed(speed) {}

std::string Robot::GetName() const { return name; }
Robot::Type Robot::GetType() const { return type; }
int Robot::GetHp() const { return hp; }
int Robot::GetMaxHp() const { return max_hp; }
int Robot::GetAttackPower() const { return attack_power; }
int Robot::GetSpeed() const { return speed; }
int Robot::GetMaxSpeed() const { return max_speed; }
int Robot::GetEnergy() const { return energy; }
int Robot::GetMaxEnergy() const { return max_energy; }
int Robot::GetExp() const { return exp; }
int Robot::GetExpToNextRank() const { return exp_for_next_rank; }
int Robot::GetRank() const { return rank; }

void Robot::ChangeHp(int amount) {
    hp = std::clamp(hp + amount, 0, max_hp);
}

void Robot::ChangeEnergy(int amount) {
    energy = std::clamp(energy + amount, 0, max_energy);
}

//Возвращает true, если ранг повысился
bool Robot::AddExp(int amount) {
    if (amount <= 0) return false;
    exp += amount;
    return CheckRankUp();
}

void Robot::ChangeSpeed(int amount) {
    if (speed + amount < 0) return;
    speed += amount;
}

void Robot::SetMaxSpeed(int new_max_speed) {
    if (new_max_speed < 0) return;
    max_speed = new_max_speed;
}

//Возвращает true, если ранг повысился
bool Robot::CheckRankUp() {
    bool leveled_up = false;
    while (exp >= exp_for_next_rank) {
        rank++;
        leveled_up = true;

        max_hp += 25;
        max_energy += 25;
        attack_power += 5;
        hp = max_hp;
        energy = max_energy;

        exp -= exp_for_next_rank;
        exp_for_next_rank *= 2;
    }
    return leveled_up;
}

void Robot::Interact(Robot* other) {
    bool is_enemy =
        (this->type == Type::Player && other->type == Type::Enemy) ||
        (this->type == Type::Enemy  && other->type == Type::Player);

    if (is_enemy) {
        if (this->energy >= Config::AttackCost) {
            other->TakeDamage(this->attack_power);
            this->ChangeEnergy(-Config::AttackCost);
            this->AddExp(5);
        }
    }
    else if (this->type == Type::Player && other->type == Type::Friend) {
        if (other->energy >= Config::HealCost) { 
            this->ChangeHp(Config::HealAmount);
            other->ChangeEnergy(-Config::HealCost);
        }
    }
}

void Robot::AddAbility(std::shared_ptr<IAbility> ability) {
    if (ability) {
        abilities.push_back(ability);
    }
}

const std::vector<std::shared_ptr<IAbility>>& Robot::GetAbilities() const {
    return abilities;
}

bool Robot::UseAbility(size_t index, Field& field, int target_x, int target_y) {
    if (index >= abilities.size()) {
        return false;
    }
    
    return abilities[index]->Use(this, field, target_x, target_y);
}

void Robot::ApplyStatus(std::shared_ptr<IStatus> new_status) {
    if (!new_status) return;

    // Ищем, нет ли уже у робота статуса с таким же именем
    for (auto& current_status : statuses) {
        if (current_status->GetName() == new_status->GetName()) {
            current_status->Stack(new_status.get());
            return;
        }
    }

    statuses.push_back(new_status);
}

void Robot::UpdateStatusesAtTurnStart() {
    for (auto& status : statuses) {
        status->OnTurnStart(this);
    }
    std::erase_if(statuses, [](const std::shared_ptr<IStatus>& s) { return s->IsExpired(); });
}

void Robot::UpdateStatusesAtTurnEnd() {
    for (auto& status : statuses) {
        status->OnTurnEnd(this);
    }
    std::erase_if(statuses, [](const std::shared_ptr<IStatus>& s) { return s->IsExpired(); });
}

bool Robot::CanMove() const {
    for (const auto& status : statuses) {
        if (!status->CanMove()) return false;
    }
    return true;
}

bool Robot::CanUseAbilities() {
    bool allowed = true;
    for (auto& status : statuses) {
        if (!status->CanUseAbilities()) {
            allowed = false;
        }
        // Оповещаем статусы о попытке использовать способность (триггер для сброса Перегрузки)
        status->OnAbilityAttempt(); 
    }
    std::erase_if(statuses, [](const std::shared_ptr<IStatus>& s) { return s->IsExpired(); });
    return allowed;
}

void Robot::TakeDamage(int damage) {
    if (damage <= 0) return;

    int final_damage = damage;
    for (auto& status : statuses) {
        final_damage = status->ProcessIncomingDamage(final_damage);
    }

    if (final_damage > 0) {
        ChangeHp(-final_damage);
    }
    
    std::erase_if(statuses, [](const std::shared_ptr<IStatus>& s) { return s->IsExpired(); });
}

const std::vector<std::shared_ptr<IStatus>>& Robot::GetStatuses() const {
    return statuses;
}

void Robot::ResetEnergy() {
    energy = max_energy;
}

void Robot::ClearStatuses() {
    statuses.clear();
}

RobotState Robot::GetState() const {
    RobotState state;

    state.name = name;
    state.type = static_cast<int>(type);

    state.hp = hp;
    state.max_hp = max_hp;
    state.attack_power = attack_power;

    state.speed = speed;
    state.max_speed = max_speed;

    state.energy = energy;
    state.max_energy = max_energy;

    state.exp = exp;
    state.exp_for_next_rank = exp_for_next_rank;
    state.rank = rank;

    state.x = x;
    state.y = y;

    // Сохраняем способности
    for (const auto& ability : abilities) {
        state.abilities.push_back({
            ability->GetName(),
            ability->GetLevel()
        });
    }

    // Сохраняем статусы
    for (const auto& status : statuses) {
        state.statuses.push_back({
            status->GetName(),
            status->GetValue()
        });
    }

    return state;
}

void Robot::RestoreState(const RobotState& state) {
    // Проверяем основные характеристики
    if (state.type < 0 || state.type > 2 ||
        state.max_hp <= 0 ||
        state.hp < 0 || state.hp > state.max_hp ||
        state.max_energy <= 0 ||
        state.energy < 0 || state.energy > state.max_energy ||
        state.attack_power < 0 ||
        state.speed < 0 ||
        state.max_speed < 0 ||
        state.exp < 0 ||
        state.exp_for_next_rank <= 0 ||
        state.rank < 1 ||
        state.exp >= state.exp_for_next_rank) {
        throw std::invalid_argument("Invalid robot state");
    }

    // Временно создаём способности
    std::vector<std::shared_ptr<IAbility>> new_abilities;

    for (const auto& ability_state : state.abilities) {
        if (ability_state.level < 1) {
            throw std::invalid_argument("Invalid ability level");
        }

        std::shared_ptr<IAbility> ability;

        if (ability_state.name == "Area Attack") {
            ability = std::make_shared<AreaAttackAbility>();
        }
        else if (ability_state.name == "Ranged Attack") {
            ability = std::make_shared<RangedAttackAbility>();
        }
        else if (ability_state.name == "Self Heal") {
            ability = std::make_shared<HealAbility>();
        }
        else if (ability_state.name == "Teleport") {
            ability = std::make_shared<TeleportAbility>();
        }
        else {
            throw std::invalid_argument("Unknown ability");
        }

        // Восстанавливаем уровень способности
        for (int i = 1; i < ability_state.level; i++) {
            ability->Upgrade();
        }

        new_abilities.push_back(ability);
    }

    // Временно создаём статусы
    std::vector<std::shared_ptr<IStatus>> new_statuses;

    for (const auto& status_state : state.statuses) {
        std::shared_ptr<IStatus> status;

        if (status_state.name == "Slow" && status_state.value > 0) {
            status = std::make_shared<SlowStatus>(status_state.value);
        }
        else if (status_state.name == "Overload" && status_state.value == 1) {
            status = std::make_shared<OverloadStatus>();
        }
        else if (status_state.name == "Burn" && status_state.value > 0) {
            status = std::make_shared<BurnStatus>(status_state.value);
        }
        else if (status_state.name == "Shield" && status_state.value > 0) {
            status = std::make_shared<ShieldStatus>(status_state.value);
        }
        else {
            throw std::invalid_argument("Invalid status");
        }

        new_statuses.push_back(status);
    }

    // Если все данные корректны, восстанавливаем робота
    name = state.name;
    type = static_cast<Type>(state.type);

    hp = state.hp;
    max_hp = state.max_hp;
    attack_power = state.attack_power;

    speed = state.speed;
    max_speed = state.max_speed;

    energy = state.energy;
    max_energy = state.max_energy;

    exp = state.exp;
    exp_for_next_rank = state.exp_for_next_rank;
    rank = state.rank;

    x = state.x;
    y = state.y;

    abilities = std::move(new_abilities);
    statuses = std::move(new_statuses);
}