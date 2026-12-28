#include "FitnessClubApp.h"
#include "ClubExceptions.h"
#include "PricingStrategies.h"
#include <iostream>
#include <limits>

FitnessClubApp::FitnessClubApp(std::unique_ptr<IClubView> view)
    : view_(std::move(view)),
      pricing_(makePricingStrategy(PricingMode::REGULAR)) {
    db_.attachObserver(&auditLog_);
    db_.loadDemoRecords();
}

void FitnessClubApp::setPricingMode(PricingMode mode) {
    pricing_ = makePricingStrategy(mode);
}

int FitnessClubApp::readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return minVal;
        }
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            view_->showError("Пустой ввод! Введите целое число.");
            continue;
        }
        size_t last = line.find_last_not_of(" \t\r\n");
        line = line.substr(first, last - first + 1);

        try {
            size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos != line.size()) {
                throw ValidationException("Введено не целое число!", line);
            }
            if (value < minVal || value > maxVal) {
                throw ValidationException(
                    "Число должно быть в диапазоне от " + std::to_string(minVal) +
                    " до " + std::to_string(maxVal) + "!", line);
            }
            return value;
        } catch (const ValidationException& ex) {
            view_->showError(ex.what());
        } catch (const std::exception&) {
            view_->showError("Некорректное число! Повторите ввод.");
        }
    }
}

std::string FitnessClubApp::readTextLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            view_->showError("Поле не может быть пустым!");
            continue;
        }
        size_t last = line.find_last_not_of(" \t\r\n");
        return line.substr(first, last - first + 1);
    }
}

void FitnessClubApp::pauseScreen() {
    std::cout << "Нажмите Enter для возврата в меню...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void FitnessClubApp::handleAddMemberDialog() {
    view_->clear();
    view_->drawBanner("РЕГИСТРАЦИЯ КЛИЕНТА ИЛИ ТРЕНЕРА");
    std::cout << "  1. Зарегистрировать нового клиента\n";
    std::cout << "  2. Добавить нового тренера\n";
    std::cout << "  0. Назад\n\n";
    int choice = readIntInRange("Выберите действие (0-2): ", 0, 2);
    if (choice == 0) {
        return;
    }
    try {
        if (choice == 1) {
            std::string name = readTextLine("ФИО клиента: ");
            std::string phone = readTextLine("Телефон: ");
            int year = readIntInRange("Год рождения (1940-2012): ", 1940, 2012);
            std::string goal = readTextLine("Цель тренировок: ");
            int tierNum = readIntInRange("Тариф (1 - Стандарт, 2 - VIP Безлимит): ", 1, 2);
            MembershipTier tier = (tierNum == 2) ? MembershipTier::VIP : MembershipTier::STANDARD;
            int id = db_.addClient(name, phone, year, goal, tier);
            view_->showNotice("Клиент зарегистрирован! Присвоен ID=" + std::to_string(id));
        } else {
            std::string name = readTextLine("ФИО тренера: ");
            std::string phone = readTextLine("Телефон: ");
            int year = readIntInRange("Год рождения (1940-2006): ", 1940, 2006);
            std::string spec = readTextLine("Специализация: ");
            std::string qual = readTextLine("Квалификация: ");
            int rate = readIntInRange("Ставка BYN/час (20-200): ", 20, 200);
            int id = db_.addTrainer(name, phone, year, spec, qual, static_cast<double>(rate));
            view_->showNotice("Тренер добавлен! Присвоен ID=" + std::to_string(id));
        }
    } catch (const ClubException& ex) {
        view_->showError(ex.what());
    }
    pauseScreen();
}

void FitnessClubApp::handleMembershipDialog() {
    view_->clear();
    view_->drawBanner("ОФОРМЛЕНИЕ И СМЕНА АБОНЕМЕНТА");
    int clientId = readIntInRange("Введите ID клиента (0 - отмена): ", 0, 10000);
    if (clientId == 0) {
        return;
    }
    try {
        const Client& c = db_.getClient(clientId);
        std::cout << "Клиент: " << c.getFullName() << " | Текущий тариф: "
                  << (c.getMembership() ? c.getMembership()->getTierName() : "Нет") << "\n";
        int tierNum = readIntInRange("Новый тариф (1 - Стандарт 12 пос., 2 - VIP Безлимит): ", 1, 2);
        MembershipTier tier = (tierNum == 2) ? MembershipTier::VIP : MembershipTier::STANDARD;
        db_.upgradeClientMembership(clientId, tier);
        view_->showNotice("Абонемент клиента успешно обновлен!");
    } catch (const ClubException& ex) {
        view_->showError(ex.what());
    }
    pauseScreen();
}

void FitnessClubApp::handleSessionDialog() {
    view_->clear();
    view_->drawBanner("ЗАПИСЬ НА ЗАНЯТИЕ И УПРАВЛЕНИЕ РАСПИСАНИЕМ");
    std::cout << "  1. Записать клиента на занятие\n";
    std::cout << "  2. Отметить занятие как проведенное\n";
    std::cout << "  3. Добавить новое занятие в расписание\n";
    std::cout << "  4. Отменить занятие\n";
    std::cout << "  0. Назад\n\n";
    int choice = readIntInRange("Выберите действие (0-4): ", 0, 4);
    if (choice == 0) {
        return;
    }
    try {
        if (choice == 1) {
            int cid = readIntInRange("ID клиента: ", 1, 10000);
            int sid = readIntInRange("ID занятия: ", 1, 10000);
            db_.bookClientToSession(cid, sid);
            view_->showNotice("Клиент успешно записан на занятие #" + std::to_string(sid));
        } else if (choice == 2) {
            int sid = readIntInRange("ID занятия для завершения: ", 1, 10000);
            db_.completeWorkoutSession(sid);
            view_->showNotice("Занятие #" + std::to_string(sid) + " проведено! Посещения и баллы начислены.");
        } else if (choice == 3) {
            std::string title = readTextLine("Название занятия: ");
            std::string hall = readTextLine("Зал проведения: ");
            std::string dt = readTextLine("Дата и время (ДД.ММ.ГГГГ ЧЧ:ММ): ");
            int tid = readIntInRange("ID тренера: ", 1, 10000);
            int cap = readIntInRange("Макс. участников (1-40): ", 1, 40);
            int sid = db_.createSession(title, hall, dt, tid, cap);
            view_->showNotice("Занятие создано! Присвоен ID=" + std::to_string(sid));
        } else if (choice == 4) {
            int sid = readIntInRange("ID занятия для отмены: ", 1, 10000);
            db_.cancelWorkoutSession(sid);
            view_->showNotice("Занятие #" + std::to_string(sid) + " отменено.");
        }
    } catch (const ClubException& ex) {
        view_->showError(ex.what());
    }
    pauseScreen();
}

void FitnessClubApp::handlePricingSwitchDialog() {
    view_->clear();
    view_->drawBanner("ВЫБОР ПОЛИТИКИ ЦЕНООБРАЗОВАНИЯ");
    std::cout << "  1. Базовый прайс (без скидок)\n";
    std::cout << "  2. Клубная лояльность (скидка 5% за каждые 50 баллов, до -20%)\n\n";
    int choice = readIntInRange("Выберите политику (1-2): ", 1, 2);
    setPricingMode(choice == 2 ? PricingMode::LOYALTY : PricingMode::REGULAR);
    view_->showNotice("Установлена политика: " + pricing_->getPolicyName());
    pauseScreen();
}

void FitnessClubApp::run() {
    while (true) {
        view_->clear();
        view_->drawMainMenu(pricing_->getPolicyName());
        int cmd = readIntInRange("olymp> Выберите действие [1-9]: ", 1, 9);
        if (cmd == 9) {
            view_->showNotice("Работа приложения «Фитнес-клуб» завершена.");
            break;
        }
        switch (cmd) {
            case 1:
                view_->clear();
                view_->drawClients(db_.getClientsByActivity(), *pricing_);
                pauseScreen();
                break;
            case 2:
                view_->clear();
                view_->drawTrainers(db_.getTrainers());
                pauseScreen();
                break;
            case 3:
                view_->clear();
                view_->drawSchedule(db_.getSessions(), db_);
                pauseScreen();
                break;
            case 4:
                handleAddMemberDialog();
                break;
            case 5:
                handleMembershipDialog();
                break;
            case 6:
                handleSessionDialog();
                break;
            case 7:
                view_->clear();
                view_->drawAnalytics(db_.computeSummary(), db_.getHalls(), pricing_->getPolicyName());
                view_->drawAuditLog(auditLog_.getEntries());
                pauseScreen();
                break;
            case 8:
                handlePricingSwitchDialog();
                break;
            default:
                break;
        }
    }
}
