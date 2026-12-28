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

void ColorTerminalView::drawFilledBar(const std::string& text, size_t width, WORD color) {
    size_t tLen = utf8Length(text);
    size_t leftPad = (width > tLen) ? (width - tLen) / 2 : 0;
    size_t rightPad = (width > tLen + leftPad) ? (width - tLen - leftPad) : 0;
    applyColor(color);
    std::cout << std::string(leftPad, ' ') << text << std::string(rightPad, ' ');
    restoreColor();
    std::cout << "\n";
}

void ColorTerminalView::drawTwoColRow(const std::string& leftKey, const std::string& leftLabel,
                                      const std::string& rightKey, const std::string& rightLabel,
                                      size_t colW) {
    WORD borderCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD keyCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD textCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

    applyColor(borderCol);
    std::cout << "│ ";
    applyColor(keyCol);
    std::cout << leftKey;
    applyColor(textCol);
    std::cout << " " << padCell(leftLabel, colW - utf8Length(leftKey) - 1);
    applyColor(borderCol);
    std::cout << " │ ";
    if (!rightKey.empty()) {
        applyColor(keyCol);
        std::cout << rightKey;
        applyColor(textCol);
        std::cout << " " << padCell(rightLabel, colW - utf8Length(rightKey) - 1);
    } else {
        std::cout << std::string(colW, ' ');
    }
    applyColor(borderCol);
    std::cout << " │\n";
    restoreColor();
}

void ColorTerminalView::clear() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(handle_, &csbi)) {
        std::cout << "\x1b[2J\x1b[H";
        return;
    }
    DWORD cellCount = static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y);
    DWORD written = 0;
    COORD home{0, 0};
    WORD defaultAttr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    FillConsoleOutputCharacterA(handle_, ' ', cellCount, home, &written);
    FillConsoleOutputAttribute(handle_, defaultAttr, cellCount, home, &written);
    SetConsoleCursorPosition(handle_, home);
}

void ColorTerminalView::drawBanner(const std::string& title) {
    WORD headerBg = BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD accent = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const size_t totalW = 80;
    drawFilledBar("  " + title + "  ", totalW, headerBg);
    applyColor(accent);
    std::cout << makeLine("▀", totalW) << "\n\n";
    restoreColor();
}

void ColorTerminalView::drawMainMenu(const std::string& pricingPolicyName) {
    WORD headerBg = BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD borderCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD dimCol = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD keyCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD exitCol = FOREGROUND_RED | FOREGROUND_INTENSITY;

    const size_t colW = 36;
    const size_t totalW = colW * 2 + 7;

    drawFilledBar("  ФИТНЕС-КЛУБ «ОЛИМП»  //  ПАНЕЛЬ АДМИНИСТРАТОРА  ", totalW, headerBg);
    std::cout << "\n";

    applyColor(borderCol);
    std::cout << "╭" << makeLine("─", colW + 2) << "┬" << makeLine("─", colW + 2) << "╮\n";
    std::cout << "│ ";
    applyColor(dimCol);
    std::cout << padCell("ПРОСМОТР И АНАЛИТИКА", colW);
    applyColor(borderCol);
    std::cout << " │ ";
    applyColor(dimCol);
    std::cout << padCell("ОПЕРАЦИИ И УПРАВЛЕНИЕ", colW);
    applyColor(borderCol);
    std::cout << " │\n";
    std::cout << "├" << makeLine("─", colW + 2) << "┼" << makeLine("─", colW + 2) << "┤\n";
    restoreColor();

    drawTwoColRow("[1]", "Клиенты и абонементы",       "[4]", "Добавить клиента / тренера", colW);
    drawTwoColRow("[2]", "Тренерский состав и рейтинг", "[5]", "Оформить / сменить тариф",   colW);
    drawTwoColRow("[3]", "Расписание занятий и залы",   "[6]", "Запись и статус занятия",    colW);
    drawTwoColRow("[7]", "Аналитика и журнал событий",  "[8]", "Политика ценообразования",   colW);

    applyColor(borderCol);
    std::cout << "├" << makeLine("─", colW + 2) << "┴" << makeLine("─", colW + 2) << "┤\n";
    std::cout << "│ ";
    applyColor(exitCol);
    std::cout << "[9]";
    applyColor(dimCol);
    std::cout << " Выход из приложения";
    std::string policyTag = "Тариф: " + pricingPolicyName;
    size_t used = 3 + utf8Length(" Выход из приложения") + utf8Length(policyTag);
    size_t gap = (totalW - 4 > used) ? (totalW - 4 - used) : 2;
    std::cout << std::string(gap, ' ');
    applyColor(keyCol);
    std::cout << policyTag;
    applyColor(borderCol);
    std::cout << " │\n";
    std::cout << "╰" << makeLine("─", totalW - 2) << "╯\n\n";
    restoreColor();
}

void ColorTerminalView::drawClients(const std::vector<const Client*>& clients,
                                    const IPricingStrategy& pricing) {
    drawBanner("КЛИЕНТЫ ФИТНЕС-КЛУБА  |  " + pricing.getPolicyName());

    WORD thBg = BACKGROUND_BLUE | BACKGROUND_GREEN | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD sepCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD hiCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD vipCol = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD textCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

    std::ostringstream hdr;
    hdr << " " << padCell("ID", 4) << padCell("ФИО клиента", 22) << padCell("Тариф", 14)
        << padCell("Ост.", 7) << padCell("Виз.", 6) << padCell("Баллы", 7)
        << padCell("Цена/мес", 11) << padCell("Акт.", 8);
    applyColor(thBg);
    std::cout << hdr.str();
    restoreColor();
    std::cout << "\n";

    for (const Client* c : clients) {
        auto m = c->getMembership();
        std::string tier = m ? m->getTierName() : "Нет";
        std::string rem = (!m) ? "-" : (m->isUnlimited() ? "Безл." : std::to_string(m->getRemainingVisits()));
        std::ostringstream priceStr, actStr;
        priceStr << std::fixed << std::setprecision(1) << (m ? pricing.computeFinalPrice(*m, c->getLoyaltyPoints()) : 0.0) << " р.";
        actStr << std::fixed << std::setprecision(2) << c->getActivityScore();

        std::cout << " ";
        applyColor(hiCol);
        std::cout << padCell(std::to_string(c->getId()), 4);
        applyColor(textCol);
        std::cout << padCell(c->getFullName(), 22);
        applyColor((m && m->hasSpaAccess()) ? vipCol : textCol);
        std::cout << padCell(tier, 14);
        applyColor(textCol);
        std::cout << padCell(rem, 7)
                  << padCell(std::to_string(c->getVisitsCompleted()), 6)
                  << padCell(std::to_string(c->getLoyaltyPoints()), 7)
                  << padCell(priceStr.str(), 11)
                  << padCell(actStr.str(), 8) << "\n";
        applyColor(sepCol);
        std::cout << makeLine("·", 80) << "\n";
        restoreColor();
    }
    std::cout << "\n";
}

void ColorTerminalView::drawTrainers(const std::map<int, Trainer>& trainers) {
    drawBanner("ТРЕНЕРСКИЙ СОСТАВ КЛУБА");

    WORD thBg = BACKGROUND_BLUE | BACKGROUND_GREEN | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD sepCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD hiCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD textCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

    std::ostringstream hdr;
    hdr << " " << padCell("ID", 4) << padCell("Тренер", 22) << padCell("Специализация", 22)
        << padCell("Ставка", 10) << padCell("Зан.", 6) << padCell("Рейт.", 8)
        << padCell("Индекс", 7);
    applyColor(thBg);
    std::cout << hdr.str();
    restoreColor();
    std::cout << "\n";

    for (const auto& pair : trainers) {
        const Trainer& t = pair.second;
        std::ostringstream rateStr, ratStr, idxStr;
        rateStr << std::fixed << std::setprecision(0) << t.getHourlyRate() << " р/ч";
        ratStr << std::fixed << std::setprecision(2) << t.getRating();
        idxStr << std::fixed << std::setprecision(2) << t.getActivityScore();

        std::cout << " ";
        applyColor(hiCol);
        std::cout << padCell(std::to_string(t.getId()), 4);
        applyColor(textCol);
        std::cout << padCell(t.getFullName(), 22)
                  << padCell(t.getSpecialization(), 22)
                  << padCell(rateStr.str(), 10)
                  << padCell(std::to_string(t.getSessionsLed()), 6)
                  << padCell(ratStr.str(), 8)
                  << padCell(idxStr.str(), 7) << "\n";
        applyColor(sepCol);
        std::cout << makeLine("·", 80) << "\n";
        restoreColor();
    }
    std::cout << "\n";
}

void ColorTerminalView::drawSchedule(const std::map<int, WorkoutSession>& sessions,
                                     const ClubDatabase& db) {
    drawBanner("РАСПИСАНИЕ ГРУППОВЫХ И ПЕРСОНАЛЬНЫХ ЗАНЯТИЙ");

    WORD thBg = BACKGROUND_BLUE | BACKGROUND_GREEN | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD sepCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD hiCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD greenCol = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD redCol = FOREGROUND_RED | FOREGROUND_INTENSITY;
    WORD cyanCol = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD textCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

    std::ostringstream hdr;
    hdr << " " << padCell("ID", 4) << padCell("Дата и время", 17) << padCell("Занятие", 26)
        << padCell("Тренер", 17) << padCell("Мест", 6) << padCell("Статус", 9);
    applyColor(thBg);
    std::cout << hdr.str();
    restoreColor();
    std::cout << "\n";

    for (const auto& pair : sessions) {
        const WorkoutSession& s = pair.second;
        std::string trainerName = db.getTrainer(s.getTrainerId()).getFullName();
        std::string slots = std::to_string(s.getEnrolledClientIds().size()) + "/" + std::to_string(s.getMaxCapacity());
        WORD stCol = textCol;
        if (s.getStatus() == SessionStatus::COMPLETED) stCol = cyanCol;
        else if (s.getStatus() == SessionStatus::OPEN) stCol = greenCol;
        else if (s.getStatus() == SessionStatus::FULL) stCol = hiCol;
        else if (s.getStatus() == SessionStatus::CANCELLED) stCol = redCol;

        std::cout << " ";
        applyColor(hiCol);
        std::cout << padCell(std::to_string(s.getId()), 4);
        applyColor(textCol);
        std::cout << padCell(s.getDateTime(), 17)
                  << padCell(s.getTitle(), 26)
                  << padCell(trainerName, 17)
                  << padCell(slots, 6);
        applyColor(stCol);
        std::cout << padCell(s.getStatusText(), 9) << "\n";
        applyColor(sepCol);
        std::cout << makeLine("·", 80) << "\n";
        restoreColor();
    }
    std::cout << "\n";
}

void ColorTerminalView::drawAnalytics(const ClubSummary& summary,
                                      const std::set<std::string>& halls,
                                      const std::string& pricingPolicyName) {
    drawBanner("СВОДНАЯ АНАЛИТИКА ФИТНЕС-КЛУБА");

    WORD borderCol = FOREGROUND_BLUE | FOREGROUND_GREEN;
    WORD lblCol = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD valCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;

    std::ostringstream revStr;
    revStr << std::fixed << std::setprecision(2) << summary.estimatedMonthlyRevenue << " BYN";

    auto printMetric = [&](const std::string& label, const std::string& value) {
        applyColor(borderCol);
        std::cout << "  ▌ ";
        applyColor(lblCol);
        std::cout << padCell(label, 34);
        applyColor(valCol);
        std::cout << value << "\n";
        restoreColor();
    };

    printMetric("Всего клиентов в базе:", std::to_string(summary.totalClients) + " (VIP: " + std::to_string(summary.vipClients) + ")");
    printMetric("Тренерский состав:", std::to_string(summary.totalTrainers));
    printMetric("Занятий в расписании:", std::to_string(summary.totalSessions) + " (проведено: " + std::to_string(summary.completedSessions) + ")");
    printMetric("Активных тренировочных зон:", std::to_string(halls.size()));
    printMetric("Расчетная месячная выручка:", revStr.str());
    printMetric("Политика ценообразования:", pricingPolicyName);
    std::cout << "\n";
}

void ColorTerminalView::drawAuditLog(const std::vector<AuditEntry>& entries) {
    WORD barCol = BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD dimCol = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD textCol = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    drawFilledBar("  ЖУРНАЛ СОБЫТИЙ КЛУБА (AuditLogObserver)  ", 80, barCol);
    size_t start = entries.size() > 8 ? entries.size() - 8 : 0;
    for (size_t i = start; i < entries.size(); ++i) {
        applyColor(dimCol);
        std::cout << "  " << entries[i].timestamp << " [" << padCell(entries[i].category, 10) << "] ";
        applyColor(textCol);
        std::cout << entries[i].details << "\n";
    }
    restoreColor();
    std::cout << "\n";
}

void ColorTerminalView::showNotice(const std::string& text) {
    WORD green = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    applyColor(green);
    std::cout << "  ✔ [OK] " << text << "\n";
    restoreColor();
}

void ColorTerminalView::showError(const std::string& text) {
    WORD red = FOREGROUND_RED | FOREGROUND_INTENSITY;
    applyColor(red);
    std::cout << "  ✖ [ОШИБКА] " << text << "\n";
    restoreColor();
}
