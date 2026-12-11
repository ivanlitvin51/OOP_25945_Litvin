#pragma once

#include "Models.hpp"

#include <string>
#include <vector>

namespace support {

// Абстрактный интерфейс алгоритма назначения оператора (паттерн Strategy).
class AssignmentStrategy {
public:
    virtual ~AssignmentStrategy() = default;
    virtual std::string name() const = 0;

    // Возвращает id выбранного оператора или пустую строку, если подходящего нет
    virtual std::string selectAgent(const Ticket& ticket,
    const std::vector<SupportAgent>& agents,
    const std::vector<Ticket>& allTickets) const = 0;
};


// Стратегия 1, учитывает навык оператора (категорию тикета) и его текущую загрузку
class SkillAndLoadStrategy : public AssignmentStrategy {
public:
    std::string name() const override { return "SkillAndLoad"; }
    std::string selectAgent(const Ticket& ticket,
    const std::vector<SupportAgent>& agents,
    const std::vector<Ticket>& allTickets) const override;
};

// Стратегия 2, выбирает любого свободного оператора с минимальным числом активных тикетов
class LeastLoadStrategy : public AssignmentStrategy {
public:
    std::string name() const override { return "LeastLoad"; }
    std::string selectAgent(const Ticket& ticket,
                            const std::vector<SupportAgent>& agents,
                            const std::vector<Ticket>& allTickets) const override;
};

} // namespace support
