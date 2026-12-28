#include "ClubDatabase.h"
#include "ClubExceptions.h"
#include "MembershipFactory.h"
#include <algorithm>
#include <sstream>

ClubDatabase::ClubDatabase()
    : nextClientId_(1),
      nextTrainerId_(1),
      nextSessionId_(1),
      nextMembershipId_(101) {}

void ClubDatabase::attachObserver(IClubObserver* observer) {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

void ClubDatabase::notify(const std::string& category, const std::string& details) const {
    for (IClubObserver* obs : observers_) {
        obs->onClubEvent(category, details);
    }
}

void ClubDatabase::loadDemoRecords() {
    clients_.clear();
    trainers_.clear();
    sessions_.clear();
    halls_.clear();
    nextClientId_ = 1;
    nextTrainerId_ = 1;
    nextSessionId_ = 1;
    nextMembershipId_ = 101;

    halls_.insert("Зал силовых тренажеров");
    halls_.insert("Студия функционального тренинга");
    halls_.insert("Зал йоги и пилатеса");
    halls_.insert("Аквазона и бассейн");

    int t1 = addTrainer("Алексей Кравчук", "+375-29-511-20-30", 1991, "Силовой тренинг", "Мастер-тренер", 55.0);
    int t2 = addTrainer("Марина Савчук", "+375-33-642-14-08", 1994, "Йога и пилатес", "Сертификат FPA", 45.0);
    int t3 = addTrainer("Дмитрий Лешкевич", "+375-29-708-93-12", 1989, "Кроссфит и кардио", "КМС по легкой атлетике", 50.0);

    int c1 = addClient("Екатерина Волкова", "+375-29-310-44-11", 1999, "Тонус и осанка", MembershipTier::VIP);
    int c2 = addClient("Илья Мартынов", "+375-33-204-88-52", 1997, "Набор мышечной массы", MembershipTier::STANDARD);
    int c3 = addClient("Ольга Демидова", "+375-29-845-19-73", 2001, "Снижение веса", MembershipTier::VIP);
    int c4 = addClient("Павел Ковальчук", "+375-44-502-61-29", 1995, "Общая выносливость", MembershipTier::STANDARD);
    int c5 = addClient("Анна Соколова", "+375-29-619-30-84", 2000, "Гибкость и стретчинг", MembershipTier::STANDARD);

    int s1 = createSession("Силовая база (верх тела)", "Зал силовых тренажеров", "28.12.2026 10:00", t1, 6);
    int s2 = createSession("Хатха-йога: баланс", "Зал йоги и пилатеса", "28.12.2026 12:30", t2, 8);
    int s3 = createSession("Функциональный кроссфит", "Студия функционального тренинга", "28.12.2026 18:00", t3, 2);
    int s4 = createSession("Вечерний пилатес", "Зал йоги и пилатеса", "29.12.2026 19:00", t2, 10);

    bookClientToSession(c1, s1);
    bookClientToSession(c2, s1);
    completeWorkoutSession(s1);

    bookClientToSession(c1, s2);
    bookClientToSession(c3, s2);
    bookClientToSession(c5, s2);
    completeWorkoutSession(s2);

    bookClientToSession(c2, s3);
    bookClientToSession(c4, s3);

    bookClientToSession(c3, s4);
    notify("СИСТЕМА", "Инициализирована демонстрационная база фитнес-клуба");
}

int ClubDatabase::addClient(const std::string& fullName, const std::string& phone, int birthYear,
                            const std::string& goal, MembershipTier tier) {
    int cid = nextClientId_++;
    int mid = nextMembershipId_++;
    auto membership = MembershipFactory::createMembership(tier, mid);
    Client client(cid, fullName, phone, birthYear, goal, membership);
    clients_.emplace(cid, std::move(client));
    notify("КЛИЕНТ", "Зарегистрирован клиент #" + std::to_string(cid) + " " + fullName +
           " (" + membership->getTierName() + ")");
    return cid;
}

int ClubDatabase::addTrainer(const std::string& fullName, const std::string& phone, int birthYear,
                             const std::string& specialization, const std::string& qualification,
                             double hourlyRate) {
    int tid = nextTrainerId_++;
    Trainer trainer(tid, fullName, phone, birthYear, specialization, qualification, hourlyRate);
    trainers_.emplace(tid, std::move(trainer));
    notify("ТРЕНЕР", "Добавлен тренер #" + std::to_string(tid) + " " + fullName +
           " [" + specialization + "]");
    return tid;
}

int ClubDatabase::createSession(const std::string& title, const std::string& hallName,
                                const std::string& dateTime, int trainerId, int maxCapacity) {
    const Trainer& tr = getTrainer(trainerId);
    int sid = nextSessionId_++;
    WorkoutSession session(sid, title, hallName, dateTime, trainerId, maxCapacity);
    halls_.insert(hallName);
    sessions_.emplace(sid, std::move(session));
    notify("РАСПИСАНИЕ", "Создано занятие #" + std::to_string(sid) + " «" + title +
           "» (тренер: " + tr.getFullName() + ")");
    return sid;
}

void ClubDatabase::upgradeClientMembership(int clientId, MembershipTier newTier) {
    Client& client = getClient(clientId);
    int mid = nextMembershipId_++;
    auto membership = MembershipFactory::createMembership(newTier, mid);
    client.assignMembership(membership);
    notify("АБОНЕМЕНТ", "Клиенту #" + std::to_string(clientId) + " (" + client.getFullName() +
           ") оформлен тариф «" + membership->getTierName() + "»");
}

void ClubDatabase::bookClientToSession(int clientId, int sessionId) {
    Client& client = getClient(clientId);
    WorkoutSession& session = getSession(sessionId);
    if (!client.getMembership()) {
        throw BookingConflictException("У клиента нет активного абонемента!");
    }
    if (!client.getMembership()->isUnlimited() && client.getMembership()->getRemainingVisits() <= 0) {
        throw BookingConflictException("Лимит посещений по абонементу клиента исчерпан!");
    }
    session.enrollClient(clientId);
    notify("ЗАПИСЬ", "Клиент " + client.getFullName() + " записан на занятие #" +
           std::to_string(sessionId) + " «" + session.getTitle() + "»");
}

void ClubDatabase::completeWorkoutSession(int sessionId) {
    WorkoutSession& session = getSession(sessionId);
    session.completeSession();
    Trainer& trainer = getTrainer(session.getTrainerId());
    trainer.recordCompletedSession();
    for (int cid : session.getEnrolledClientIds()) {
        Client& client = getClient(cid);
        client.registerVisit();
    }
    notify("ЗАНЯТИЕ", "Проведено занятие #" + std::to_string(sessionId) + " «" +
           session.getTitle() + "», участников: " +
           std::to_string(session.getEnrolledClientIds().size()));
}

void ClubDatabase::cancelWorkoutSession(int sessionId) {
    WorkoutSession& session = getSession(sessionId);
    session.cancelSession();
    notify("ОТМЕНА", "Занятие #" + std::to_string(sessionId) + " «" +
           session.getTitle() + "» отменено");
}

Client& ClubDatabase::getClient(int id) {
    auto it = clients_.find(id);
    if (it == clients_.end()) {
        throw RecordNotFoundException("Клиент", id);
    }
    return it->second;
}

const Client& ClubDatabase::getClient(int id) const {
    auto it = clients_.find(id);
    if (it == clients_.end()) {
        throw RecordNotFoundException("Клиент", id);
    }
    return it->second;
}

Trainer& ClubDatabase::getTrainer(int id) {
    auto it = trainers_.find(id);
    if (it == trainers_.end()) {
        throw RecordNotFoundException("Тренер", id);
    }
    return it->second;
}

const Trainer& ClubDatabase::getTrainer(int id) const {
    auto it = trainers_.find(id);
    if (it == trainers_.end()) {
        throw RecordNotFoundException("Тренер", id);
    }
    return it->second;
}

WorkoutSession& ClubDatabase::getSession(int id) {
    auto it = sessions_.find(id);
    if (it == sessions_.end()) {
        throw RecordNotFoundException("Занятие", id);
    }
    return it->second;
}

const WorkoutSession& ClubDatabase::getSession(int id) const {
    auto it = sessions_.find(id);
    if (it == sessions_.end()) {
        throw RecordNotFoundException("Занятие", id);
    }
    return it->second;
}

const std::map<int, Client>& ClubDatabase::getClients() const {
    return clients_;
}

const std::map<int, Trainer>& ClubDatabase::getTrainers() const {
    return trainers_;
}

const std::map<int, WorkoutSession>& ClubDatabase::getSessions() const {
    return sessions_;
}

const std::set<std::string>& ClubDatabase::getHalls() const {
    return halls_;
}

std::vector<const Client*> ClubDatabase::getClientsByActivity() const {
    std::vector<const Client*> result;
    result.reserve(clients_.size());
    for (const auto& pair : clients_) {
        result.push_back(&pair.second);
    }
    std::sort(result.begin(), result.end(), [](const Client* a, const Client* b) {
        if (a->getVisitsCompleted() != b->getVisitsCompleted()) {
            return a->getVisitsCompleted() > b->getVisitsCompleted();
        }
        if (a->getLoyaltyPoints() != b->getLoyaltyPoints()) {
            return a->getLoyaltyPoints() > b->getLoyaltyPoints();
        }
        return a->getFullName() < b->getFullName();
    });
    return result;
}

ClubSummary ClubDatabase::computeSummary() const {
    ClubSummary sum{};
    sum.totalClients = clients_.size();
    sum.totalTrainers = trainers_.size();
    sum.totalSessions = sessions_.size();
    for (const auto& pair : sessions_) {
        if (pair.second.getStatus() == SessionStatus::COMPLETED) {
            ++sum.completedSessions;
        }
    }
    for (const auto& pair : clients_) {
        auto m = pair.second.getMembership();
        if (m) {
            if (m->hasSpaAccess()) {
                ++sum.vipClients;
            }
            sum.estimatedMonthlyRevenue += m->calculateMonthlyCost();
        }
    }
    return sum;
}
