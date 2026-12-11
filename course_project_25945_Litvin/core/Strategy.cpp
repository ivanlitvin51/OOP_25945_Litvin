#include "Strategy.hpp"

namespace support {
namespace {

// Активные тикеты агента
int countActiveForAgent(const std::string& agentId, const std::vector<Ticket>& allTickets) {
    int count = 0;
    for (const Ticket& t : allTickets) {
        if (t.isActive() && t.getAgentId() == agentId) {
            ++count;
        }
    }
    return count;
}

// Поиск самого свободного агента (при requireSkill проверяем навык)
std::string findLeastLoaded(const Ticket& ticket,
    const std::vector<SupportAgent>& agents,
    const std::vector<Ticket>& allTickets,
    bool requireSkill) {

    std::string bestId;
    int bestLoad = 1000000;

    for (const SupportAgent& agent : agents) {
        if (requireSkill && !agent.hasSkill(ticket.getCategory())) {
            continue;
        }
        int load = countActiveForAgent(agent.getId(), allTickets);
        // Проверяем лимит тикетов у агента
        if (load < agent.getMaxActiveTickets() && load < bestLoad) {
            bestLoad = load;
            bestId = agent.getId();
        }
    }
    return bestId;
}

} // namespace

std::string SkillAndLoadStrategy::selectAgent(const Ticket& ticket,
    const std::vector<SupportAgent>& agents,
    const std::vector<Ticket>& allTickets)
    
    const {
    return findLeastLoaded(ticket, agents, allTickets, true);
}

std::string LeastLoadStrategy::selectAgent(const Ticket& ticket,
    const std::vector<SupportAgent>& agents,
    const std::vector<Ticket>& allTickets) 

    const {
    return findLeastLoaded(ticket, agents, allTickets, false);
}

} // namespace support
