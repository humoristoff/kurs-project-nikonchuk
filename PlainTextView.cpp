#include "PlainTextView.h"
#include <iomanip>
#include <iostream>

void PlainTextView::clear() {
    std::cout << "\n";
}

void PlainTextView::drawBanner(const std::string& title) {
    std::cout << "=== " << title << " ===\n";
}

void PlainTextView::drawMainMenu(const std::string& pricingPolicyName) {
    drawBanner("ФИТНЕС-КЛУБ ОЛИМП");
    std::cout << "Тарифная политика: " << pricingPolicyName << "\n";
    std::cout << "1. Клиенты | 2. Тренеры | 3. Расписание | 4. Добавить | 5. Абонемент\n";
    std::cout << "6. Запись и статус | 7. Аналитика и журнал | 8. Цены | 9. Выход\n";
}

void PlainTextView::drawClients(const std::vector<const Client*>& clients,
                                const IPricingStrategy& pricing) {
    drawBanner("КЛИЕНТЫ");
    for (const Client* c : clients) {
        auto m = c->getMembership();
        std::cout << c->formatBrief() << " | Тариф: " << (m ? m->getTierName() : "Нет")
                  << " | Цена/мес: " << std::fixed << std::setprecision(1)
                  << (m ? pricing.computeFinalPrice(*m, c->getLoyaltyPoints()) : 0.0) << "\n";
    }
}

void PlainTextView::drawTrainers(const std::map<int, Trainer>& trainers) {
    drawBanner("ТРЕНЕРЫ");
    for (const auto& pair : trainers) {
        const Trainer& t = pair.second;
        std::cout << t.formatBrief() << " | Ставка: " << t.getHourlyRate()
                  << " | Рейтинг: " << t.getRating() << "\n";
    }
}

void PlainTextView::drawSchedule(const std::map<int, WorkoutSession>& sessions,
                                 const ClubDatabase& db) {
    drawBanner("РАСПИСАНИЕ");
    for (const auto& pair : sessions) {
        const WorkoutSession& s = pair.second;
        std::cout << s.formatBrief() << " | Тренер: " << db.getTrainer(s.getTrainerId()).getFullName()
                  << " | Статус: " << s.getStatusText() << "\n";
    }
}

void PlainTextView::drawAnalytics(const ClubSummary& summary,
                                  const std::set<std::string>& halls,
                                  const std::string& pricingPolicyName) {
    drawBanner("АНАЛИТИКА");
    std::cout << "Клиентов: " << summary.totalClients << " | VIP: " << summary.vipClients
              << " | Тренеров: " << summary.totalTrainers
              << " | Залов: " << halls.size()
              << " | Выручка: " << summary.estimatedMonthlyRevenue
              << " | Политика: " << pricingPolicyName << "\n";
}

void PlainTextView::drawAuditLog(const std::vector<AuditEntry>& entries) {
    for (const auto& e : entries) {
        std::cout << "[" << e.timestamp << "] " << e.category << ": " << e.details << "\n";
    }
}

void PlainTextView::showNotice(const std::string& text) {
    std::cout << "[OK] " << text << "\n";
}

void PlainTextView::showError(const std::string& text) {
    std::cout << "[ERROR] " << text << "\n";
}
