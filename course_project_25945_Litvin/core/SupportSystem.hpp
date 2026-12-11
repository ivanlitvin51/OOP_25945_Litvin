#pragma once

#include "Models.hpp"
#include "Strategy.hpp"

#include <string>
#include <vector>

namespace support {

// Статистика системы
struct SystemMetrics {
    int totalTickets = 0;
    int openTickets = 0;
    int resolvedTickets = 0;
    int closedTickets = 0;
    int escalatedTickets = 0;
    int slaBreachedTickets = 0;
    double slaCompliancePercent = 100.0;
    double averageResolutionHours = 0.0;
};


// Класс системы поддержки
class SupportSystem {
public:
    SupportSystem();

    // Добавление пользователей
    void addClient(const Client& client);
    void addAgent(const SupportAgent& agent);
    void addSupervisor(const Supervisor& supervisor);

    // Полиморфный поиск любого пользователя по ID
    const User* findUser(const std::string& userId) const;
    const std::vector<SupportAgent>& getAgents() const { return agents_; }

    // Выбор стратегии
    void useSkillAndLoadStrategy() { strategy_ = &skillStrategy_; }
    void useLeastLoadStrategy() { strategy_ = &leastLoadStrategy_; }
    std::string currentStrategyName() const { return strategy_->name(); }

    int getCurrentHour() const { return currentHour_; }

    // Операции с тикетами
    int createTicket(const std::string& clientId,
    const std::string& title,
    const std::string& description,
    TicketCategory category,
    Severity severity);

    void assignTicket(int ticketId, const std::string& agentId, const std::string& actorId);
    bool autoAssignTicket(int ticketId, const std::string& actorId);

    void changeStatus(int ticketId,
    TicketStatus nextStatus,
    const std::string& actorId,
    const std::string& note = "");
    
    void addComment(int ticketId, const std::string& authorId, const std::string& text);

    void advanceTime(int hours);
    std::vector<int> checkSlaAndEscalate(const std::string& supervisorId);

    // Поиск, очередь и статистика
    const Ticket* findTicket(int ticketId) const;
    std::vector<Ticket> getPrioritizedQueue() const;
    std::vector<Ticket> searchByText(const std::string& query) const;
    int countAgentActiveTickets(const std::string& agentId) const;
    SystemMetrics computeMetrics() const;

    // Работа с файлами
    void saveToFile(const std::string& filePath) const;
    void loadFromFile(const std::string& filePath);

private:
    // Математическая модель приоритета: P(t) = 3*Severity + 1.5*Tier + 0.25*WaitHours (+3 при эскалации)
    static double calculatePriority(Severity severity,
    ClientTier tier,
    TicketStatus status,
    int waitHours);

    // Расчёт срока SLA
    static int calculateSlaHours(Severity severity, ClientTier tier);

    Ticket& requireTicket(int ticketId);
    const User& requireUser(const std::string& userId) const;

    std::vector<Client> clients_;
    std::vector<SupportAgent> agents_;
    std::vector<Supervisor> supervisors_;
    std::vector<Ticket> tickets_;

    int currentHour_ = 0;
    int nextTicketId_ = 1;

    // Обе стратегии лежат внутри объекта, strategy_ полиморфно указывает на активную
    SkillAndLoadStrategy skillStrategy_;
    LeastLoadStrategy leastLoadStrategy_;
    AssignmentStrategy* strategy_;
};

} // namespace support
