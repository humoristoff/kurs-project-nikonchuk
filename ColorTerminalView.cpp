#include "ColorTerminalView.h"
#include <iomanip>
#include <iostream>
#include <sstream>

ColorTerminalView::ColorTerminalView()
    : handle_(GetStdHandle(STD_OUTPUT_HANDLE)) {}

void ColorTerminalView::applyColor(WORD color) {
    SetConsoleTextAttribute(handle_, color);
}

void ColorTerminalView::restoreColor() {
    SetConsoleTextAttribute(handle_, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

size_t ColorTerminalView::utf8Length(const std::string& s) {
    size_t len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) {
            ++len;
        }
    }
    return len;
}

std::string ColorTerminalView::padCell(const std::string& s, size_t width) {
    size_t len = utf8Length(s);
    if (len >= width) {
        return s;
    }
    return s + std::string(width - len, ' ');
}

std::string ColorTerminalView::makeLine(const std::string& unit, size_t count) {
    std::string out;
    out.reserve(unit.size() * count);
    for (size_t i = 0; i < count; ++i) {
        out += unit;
    }
    return out;
}

void ColorTerminalView::drawRow(const std::string& content, size_t innerWidth, WORD frameColor) {
    applyColor(frameColor);
    std::cout << "│ ";
    restoreColor();
    std::cout << padCell(content, innerWidth);
    applyColor(frameColor);
    std::cout << " │\n";
    restoreColor();
}

void ColorTerminalView::clear() {
    std::cout << "\n";
}

void ColorTerminalView::drawBanner(const std::string& title) {
    const size_t minW = 66;
    size_t tLen = utf8Length(title);
    size_t innerW = (tLen + 4 > minW) ? (tLen + 4) : minW;
    std::string bar = makeLine("═", innerW + 2);
    WORD magenta = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;

    applyColor(magenta);
    std::cout << "╔" << bar << "╗\n";
    std::cout << "║ ";
    applyColor(yellow);
    size_t leftPad = (innerW - tLen) / 2;
    size_t rightPad = innerW - tLen - leftPad;
    std::cout << std::string(leftPad, ' ') << title << std::string(rightPad, ' ');
    applyColor(magenta);
    std::cout << " ║\n";
    std::cout << "╚" << bar << "╝\n\n";
    restoreColor();
}

void ColorTerminalView::drawMainMenu(const std::string& pricingPolicyName) {
    drawBanner("ФИТНЕС-КЛУБ «ОЛИМП» - СИСТЕМА УПРАВЛЕНИЯ И УЧЕТА");

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD magenta = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    applyColor(cyan);
    std::cout << "Активная ценовая политика: [" << pricingPolicyName << "]\n\n";
    restoreColor();

    const size_t w = 56;
    std::string top = "┌" + makeLine("─", w + 2) + "┐\n";
    std::string bot = "└" + makeLine("─", w + 2) + "┘\n\n";

    applyColor(magenta);
    std::cout << top;
    restoreColor();
    drawRow("1. Клиенты клуба и их абонементы", w, magenta);
    drawRow("2. Тренерский состав и рейтинги", w, magenta);
    drawRow("3. Расписание тренировок и залы", w, magenta);
    drawRow("4. Зарегистрировать клиента или тренера", w, magenta);
    drawRow("5. Оформить или сменить абонемент клиента", w, magenta);
    drawRow("6. Запись на занятие и управление статусом", w, magenta);
    drawRow("7. Сводная аналитика и журнал событий (Observer)", w, magenta);
    drawRow("8. Переключить политику ценообразования", w, magenta);
    drawRow("9. Завершить работу приложения", w, magenta);
    applyColor(magenta);
    std::cout << bot;
    restoreColor();
}

void ColorTerminalView::drawClients(const std::vector<const Client*>& clients,
                                    const IPricingStrategy& pricing) {
    drawBanner("КЛИЕНТЫ ФИТНЕС-КЛУБА | " + pricing.getPolicyName());

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const size_t w = 80;
    std::string top = "┌" + makeLine("─", w + 2) + "┐\n";
    std::string mid = "├" + makeLine("─", w + 2) + "┤\n";
    std::string bot = "└" + makeLine("─", w + 2) + "┘\n\n";

    applyColor(cyan);
    std::cout << top;
    std::cout << "│ ";
    applyColor(yellow);
    std::cout << padCell("ID", 4) << padCell("ФИО клиента", 22) << padCell("Тариф", 14)
              << padCell("Ост.", 7) << padCell("Виз.", 6) << padCell("Баллы", 7)
              << padCell("Цена/мес", 11) << padCell("Акт.", 9);
    applyColor(cyan);
    std::cout << " │\n" << mid;
    restoreColor();

    for (const Client* c : clients) {
        auto m = c->getMembership();
        std::string tier = m ? m->getTierName() : "Нет";
        std::string rem = (!m) ? "-" : (m->isUnlimited() ? "Безл." : std::to_string(m->getRemainingVisits()));
        std::ostringstream priceStr, actStr;
        priceStr << std::fixed << std::setprecision(1) << (m ? pricing.computeFinalPrice(*m, c->getLoyaltyPoints()) : 0.0) << " р.";
        actStr << std::fixed << std::setprecision(2) << c->getActivityScore();

        std::string row = padCell(std::to_string(c->getId()), 4)
                        + padCell(c->getFullName(), 22)
                        + padCell(tier, 14)
                        + padCell(rem, 7)
                        + padCell(std::to_string(c->getVisitsCompleted()), 6)
                        + padCell(std::to_string(c->getLoyaltyPoints()), 7)
                        + padCell(priceStr.str(), 11)
                        + padCell(actStr.str(), 9);
        drawRow(row, w, cyan);
    }

    applyColor(cyan);
    std::cout << bot;
    restoreColor();
}

void ColorTerminalView::drawTrainers(const std::map<int, Trainer>& trainers) {
    drawBanner("ТРЕНЕРСКИЙ СОСТАВ КЛУБА");

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const size_t w = 80;
    std::string top = "┌" + makeLine("─", w + 2) + "┐\n";
    std::string mid = "├" + makeLine("─", w + 2) + "┤\n";
    std::string bot = "└" + makeLine("─", w + 2) + "┘\n\n";

    applyColor(cyan);
    std::cout << top;
    std::cout << "│ ";
    applyColor(yellow);
    std::cout << padCell("ID", 4) << padCell("Тренер", 22) << padCell("Специализация", 22)
              << padCell("Ставка", 10) << padCell("Зан.", 6) << padCell("Рейт.", 8)
              << padCell("Индекс", 8);
    applyColor(cyan);
    std::cout << " │\n" << mid;
    restoreColor();

    for (const auto& pair : trainers) {
        const Trainer& t = pair.second;
        std::ostringstream rateStr, ratStr, idxStr;
        rateStr << std::fixed << std::setprecision(0) << t.getHourlyRate() << " р/ч";
        ratStr << std::fixed << std::setprecision(2) << t.getRating();
        idxStr << std::fixed << std::setprecision(2) << t.getActivityScore();

        std::string row = padCell(std::to_string(t.getId()), 4)
                        + padCell(t.getFullName(), 22)
                        + padCell(t.getSpecialization(), 22)
                        + padCell(rateStr.str(), 10)
                        + padCell(std::to_string(t.getSessionsLed()), 6)
                        + padCell(ratStr.str(), 8)
                        + padCell(idxStr.str(), 8);
        drawRow(row, w, cyan);
    }

    applyColor(cyan);
    std::cout << bot;
    restoreColor();
}

void ColorTerminalView::drawSchedule(const std::map<int, WorkoutSession>& sessions,
                                     const ClubDatabase& db) {
    drawBanner("РАСПИСАНИЕ ГРУППОВЫХ И ПЕРСОНАЛЬНЫХ ЗАНЯТИЙ");

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const size_t w = 84;
    std::string top = "┌" + makeLine("─", w + 2) + "┐\n";
    std::string mid = "├" + makeLine("─", w + 2) + "┤\n";
    std::string bot = "└" + makeLine("─", w + 2) + "┘\n\n";

    applyColor(cyan);
    std::cout << top;
    std::cout << "│ ";
    applyColor(yellow);
    std::cout << padCell("ID", 4) << padCell("Дата и время", 18) << padCell("Занятие", 27)
              << padCell("Тренер", 18) << padCell("Мест", 7) << padCell("Статус", 10);
    applyColor(cyan);
    std::cout << " │\n" << mid;
    restoreColor();

    for (const auto& pair : sessions) {
        const WorkoutSession& s = pair.second;
        std::string trainerName = db.getTrainer(s.getTrainerId()).getFullName();
        std::string slots = std::to_string(s.getEnrolledClientIds().size()) + "/" + std::to_string(s.getMaxCapacity());
        std::string row = padCell(std::to_string(s.getId()), 4)
                        + padCell(s.getDateTime(), 18)
                        + padCell(s.getTitle(), 27)
                        + padCell(trainerName, 18)
                        + padCell(slots, 7)
                        + padCell(s.getStatusText(), 10);
        drawRow(row, w, cyan);
    }

    applyColor(cyan);
    std::cout << bot;
    restoreColor();
}

void ColorTerminalView::drawAnalytics(const ClubSummary& summary,
                                      const std::set<std::string>& halls,
                                      const std::string& pricingPolicyName) {
    drawBanner("СВОДНАЯ АНАЛИТИКА ФИТНЕС-КЛУБА");

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    const size_t w = 66;
    std::string top = "┌" + makeLine("─", w + 2) + "┐\n";
    std::string bot = "└" + makeLine("─", w + 2) + "┘\n\n";

    std::ostringstream revStr;
    revStr << std::fixed << std::setprecision(2) << summary.estimatedMonthlyRevenue << " BYN";

    applyColor(cyan);
    std::cout << top;
    restoreColor();
    drawRow("Всего клиентов в базе:          " + std::to_string(summary.totalClients) +
            " (из них VIP: " + std::to_string(summary.vipClients) + ")", w, cyan);
    drawRow("Тренерский состав:              " + std::to_string(summary.totalTrainers), w, cyan);
    drawRow("Занятий в расписании:           " + std::to_string(summary.totalSessions) +
            " (проведено: " + std::to_string(summary.completedSessions) + ")", w, cyan);
    drawRow("Активных тренировочных зон:     " + std::to_string(halls.size()), w, cyan);
    drawRow("Расчетная месячная выручка:     " + revStr.str(), w, cyan);
    drawRow("Политика ценообразования:       " + pricingPolicyName, w, cyan);
    applyColor(cyan);
    std::cout << bot;
    restoreColor();
}

void ColorTerminalView::drawAuditLog(const std::vector<AuditEntry>& entries) {
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    applyColor(yellow);
    std::cout << "Журнал событий клуба (последние записи AuditLogObserver):\n";
    restoreColor();

    size_t start = entries.size() > 8 ? entries.size() - 8 : 0;
    for (size_t i = start; i < entries.size(); ++i) {
        std::cout << "  [" << entries[i].timestamp << "] [" << entries[i].category << "] "
                  << entries[i].details << "\n";
    }
    std::cout << "\n";
}

void ColorTerminalView::showNotice(const std::string& text) {
    WORD green = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    applyColor(green);
    std::cout << "[OK] " << text << "\n";
    restoreColor();
}

void ColorTerminalView::showError(const std::string& text) {
    WORD red = FOREGROUND_RED | FOREGROUND_INTENSITY;
    applyColor(red);
    std::cout << "[ОШИБКА] " << text << "\n";
    restoreColor();
}
