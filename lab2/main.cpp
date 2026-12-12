#include "postal/postal.h"

#include <ctime>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace postal;

static Address makeAddr(const std::string &code,
                        const std::string &street = "Lenina",
                        const std::string &house = "12") {
  return Address("BY", "Minsk region", "Minsk", street, house, "",
                 PostalCode(code, "BY", "NNNNNN"),
                 GPSPosition(53.9023, 27.5623, 5, 0));
}

static Sender *makeSender(const std::string &id, const std::string &first,
                          const std::string &last) {
  auto *s = new Sender();
  s->setId(id);
  s->setFirstName(first);
  s->setLastName(last);
  s->setPhone("+375291234567");
  s->setAddress(makeAddr("220001"));
  s->registerAccount();
  return s;
}

static Recipient *makeRecipient(const std::string &id, const std::string &first,
                                const std::string &last) {
  auto *r = new Recipient();
  r->setId(id);
  r->setFirstName(first);
  r->setLastName(last);
  r->setAddress(makeAddr("220002", "Pushkina", "5"));
  return r;
}

static Postman *makePostman(PostOffice *office) {
  auto *p = new Postman();
  p->setId("P-001");
  p->setFirstName("Petr");
  p->setLastName("Sidorov");
  p->setEmployeeId("EMP-100");
  p->setAssignedOffice(office);
  return p;
}

static PostOffice *makeOffice(PostalService *svc) {
  auto *office =
      new PostOffice("220001", makeAddr("220001"), {}, {}, {}, true, "MSK");
  svc->registerOffice(office, "MSK");
  return office;
}

static void pay(MailItem *item) {
  Money cost = item->calculatePostage();
  item->getPostage().setAmount(cost);
  item->getPostage().setPaid(true);
}

static PostalService *makeService() {
  auto *svc = new PostalService("National Post",
                                makeAddr("220000", "Nezavisimosti", "1"), 1949);
  svc->setTracking(new TrackingSystem());
  svc->setNotifications(new NotificationService());
  auto *region = new PostalRegion("MSK", "Minsk region", {}, 2'000'000);
  svc->registerRegion(region);
  return svc;
}

static void scenario1_LetterDelivery() {
  std::cout << "[1] Письмо: отправка, трекинг, доставка\n";
  auto *svc = makeService();
  auto *office = makeOffice(svc);
  auto *sender = makeSender("S-1", "Ivan", "Petrov");
  office->registerSender(sender);
  auto *recipient = makeRecipient("R-1", "Anna", "Kozlova");

  auto *letter = new Letter();
  letter->setId("L-1");
  letter->setSender(sender);
  letter->setRecipient(recipient);
  letter->setSenderAddress(sender->getAddress());
  letter->setRecipientAddress(recipient->getAddress());
  letter->setWeight(Weight(50, "g", 0));
  letter->setPageCount(2);
  letter->setEnvelopeType("C6");
  letter->setContentType("text/plain");
  letter->setPriority(2);
  letter->setPostage(Postage(Money(0, "BYN", 2), letter->getWeight(),
                             MailCategory("letter", 500, 2000, "LTR"),
                             DeliveryZone("Z1", "local", 1000, {"Minsk"}),
                             false));
  letter->fold();
  letter->seal();
  pay(letter);

  TrackingNumber tn = svc->sendMail(letter, sender, office);
  std::cout << "  Тариф: " << letter->calculatePostage().format() << "\n";
  std::cout << "  Трек: " << tn.format() << "\n";

  auto *postman = makePostman(office);
  postman->loadBag({letter});
  std::cout << "  Доставлено: "
            << (svc->deliver(letter, postman) ? "да" : "нет") << "\n";
}

static void scenario2_InsuredMail() {
  std::cout << "[2] Ценная посылка: страховка и компенсация при утере\n";
  auto *svc = makeService();
  auto *office = makeOffice(svc);
  auto *sender = makeSender("S-2", "Elena", "Smirnova");
  office->registerSender(sender);
  auto *recipient = makeRecipient("R-2", "Dmitry", "Volkov");

  auto *mail = new InsuredMail();
  mail->setId("I-1");
  mail->setSender(sender);
  mail->setRecipient(recipient);
  mail->setSenderAddress(sender->getAddress());
  mail->setRecipientAddress(recipient->getAddress());
  mail->setWeight(Weight(800, "g", 100));
  mail->setPriority(1);
  mail->setInsurance(
      Insurance("POL-1", 500000, 25000, std::time(nullptr), true));
  mail->setDeclaredValueMinor(500000);
  mail->setPolicyNumber("POL-1");
  mail->getPostage().setAmount(Money(0, "BYN", 2));
  mail->getPostage().setWeight(mail->getWeight());
  mail->getPostage().setPaid(true);

  std::cout << "  Тариф (с премией): " << mail->calculatePostage().format()
            << "\n";
  std::cout << "  Премия страховки: " << mail->calculatePremium() << " коп.\n";

  mail->setClaimEligible(true);
  mail->updateStatus("lost");
  long long paid = mail->compensateIfLost();
  std::cout << "  Отправление утеряно, выплачено: " << paid << " коп.\n";
}

static void scenario3_International() {
  std::cout << "[3] Международная отправка: таможенная декларация и досмотр\n";
  auto *svc = makeService();
  auto *office = makeOffice(svc);
  auto *sender = makeSender("S-3", "Pavel", "Morozov");
  office->registerSender(sender);

  auto *recipient = makeRecipient("R-3", "John", "Smith");
  recipient->getAddress() = Address(
      "DE", "Berlin region", "Berlin", "Hauptstr", "10", "",
      PostalCode("10115", "DE", "NNNNNN"), GPSPosition(52.52, 13.405, 5, 0));

  auto *mail = new InternationalMail();
  mail->setId("INT-1");
  mail->setSender(sender);
  mail->setRecipient(recipient);
  mail->setSenderAddress(sender->getAddress());
  mail->setRecipientAddress(recipient->getAddress());
  mail->setWeight(Weight(500, "g", 0));
  mail->setPriority(2);
  mail->setRequiresCustoms(true);
  mail->setOriginCountry("BY");
  mail->setDestCountry("DE");
  mail->setCustoms(CustomsDeclaration());
  mail->getCustoms().setOriginCountry("BY");
  mail->getCustoms().setDestinationCountry("DE");
  mail->getCustoms().declare("books", 30000);
  mail->getCustoms().applyTariff(0.05);
  pay(mail);

  std::cout << "  Декларация валидна: "
            << (mail->validateCustoms() ? "да" : "нет") << "\n";
  std::cout << "  Стоимость с тарифом: " << mail->getCustoms().totalWithTariff()
            << " коп.\n";

  CustomsOfficer officer;
  officer.setCountry("DE");
  officer.setEmployeeId("CO-1");
  officer.setFirstName("Klaus");
  officer.setLastName("Müller");
  mail->passCustoms(officer);
  std::cout << "  Таможня пройдена, статус: " << mail->getStatus().format()
            << "\n";
}

static void scenario4_CashOnDelivery() {
  std::cout << "[4] Наложенный платёж: взыскание суммы с получателя\n";
  auto *svc = makeService();
  auto *office = makeOffice(svc);
  auto *sender = makeSender("S-4", "Maria", "Novik");
  office->registerSender(sender);
  auto *recipient = makeRecipient("R-4", "Oleg", "Belenko");

  auto *mail = new CashOnDeliveryMail();
  mail->setId("COD-1");
  mail->setSender(sender);
  mail->setRecipient(recipient);
  mail->setSenderAddress(sender->getAddress());
  mail->setRecipientAddress(recipient->getAddress());
  mail->setWeight(Weight(1200, "g", 200));
  mail->setPriority(3);
  mail->setCod(CashOnDelivery());
  mail->getCod().setAmountMinor(150000);
  pay(mail);

  std::cout << "  Сумма к взысканию: " << mail->getCod().getAmountMinor()
            << " коп.\n";
  mail->collectPayment();
  std::cout << "  Оплата получена: " << mail->getCod().describe() << "\n";
  mail->setReleaseAuthorized(true);
  mail->releaseToRecipient(recipient->getFullName());
  std::cout << "  Выдано получателю. Статус: " << mail->getStatus().format()
            << "\n";
}

static void scenario5_Polymorphism() {
  std::cout << "[5] Полиморфизм: один интерфейс — разная тарификация\n";
  std::vector<MailItem *> items;
  auto *sender = makeSender("S-5", "Test", "Sender");
  auto *recipient = makeRecipient("R-5", "Test", "Recipient");

  auto *letter = new Letter();
  letter->setId("L");
  letter->setSender(sender);
  letter->setRecipient(recipient);
  letter->setSenderAddress(sender->getAddress());
  letter->setRecipientAddress(recipient->getAddress());
  letter->setWeight(Weight(50, "g", 0));
  letter->setPageCount(1);
  letter->getPostage().setAmount(Money(0, "BYN", 2));
  letter->getPostage().setPaid(true);

  auto *parcel = new Parcel();
  parcel->setId("P");
  parcel->setSender(sender);
  parcel->setRecipient(recipient);
  parcel->setSenderAddress(sender->getAddress());
  parcel->setRecipientAddress(recipient->getAddress());
  parcel->setWeight(Weight(2000, "g", 100));
  parcel->setFragile(true);
  parcel->setLengthCm(30);
  parcel->setWidthCm(20);
  parcel->setHeightCm(15);
  parcel->getPostage().setAmount(Money(0, "BYN", 2));
  parcel->getPostage().setPaid(true);

  auto *express = new ExpressMail();
  express->setId("E");
  express->setSender(sender);
  express->setRecipient(recipient);
  express->setSenderAddress(sender->getAddress());
  express->setRecipientAddress(recipient->getAddress());
  express->setWeight(Weight(100, "g", 0));
  express->calculateExpressFee();
  express->getPostage().setAmount(Money(0, "BYN", 2));
  express->getPostage().setPaid(true);

  items = {letter, parcel, express};
  for (auto *it : items) {
    std::cout << "  " << it->getDescription() << " -> "
              << it->calculatePostage().format() << "\n";
  }
}

static void scenario6_Exceptions() {
  std::cout << "[6] Обработка исключений предметной области\n";
  auto *svc = makeService();
  auto *office = makeOffice(svc);
  auto *sender = makeSender("S-6", "X", "Y");
  office->registerSender(sender);
  auto *recipient = makeRecipient("R-6", "Z", "W");

  auto run = [](const std::string &tag, std::function<void()> fn) {
    try {
      fn();
      std::cout << "  [" << tag << "] нет исключения (неожиданно)\n";
    } catch (const PostalException &e) {
      std::cout << "  [" << tag << "] " << e.what() << "\n";
    } catch (const std::exception &e) {
      std::cout << "  [" << tag << "] std::exception: " << e.what() << "\n";
    }
  };

  run("невалидный адрес", [&]() {
    Address bad;
    bad.setCountry("");
    bad.setCity("");
    bad.setStreet("");
    if (!bad.validate())
      throw InvalidAddressException("incomplete address");
  });

  run("закрытое отделение", [&]() {
    office->close();
    Letter l;
    l.setId("x");
    office->acceptMail(&l);
  });

  run("невалидный трек-номер", [&]() {
    TrackingNumber bad("XYZ", "", "", -1);
    Letter l;
    l.assignTrackingNumber(bad);
  });

  run("превышение веса категории", [&]() {
    MailCategory cat("letter", 500, 2000, "LTR");
    cat.calculateRate(5000);
  });

  run("отправление недоставляемо", [&]() {
    Letter l;
    l.setId("u");
    l.setSender(sender);
    l.setRecipient(recipient);
    l.setSenderAddress(sender->getAddress());
    l.setRecipientAddress(recipient->getAddress());
    // postage не оплачена -> isDeliverable() = false
    Postman pm;
    pm.setAssignedOffice(office);
    pm.deliver(&l);
  });

  run("страховая сумма превышена", [&]() {
    Insurance ins("P", 100000, 0, 0, true);
    ins.payOut(500000);
  });
}

int main() {
  const std::vector<std::pair<std::string, std::function<void()>>> scenarios = {
      {"Отправка письма и доставка", scenario1_LetterDelivery},
      {"Ценная посылка со страховкой", scenario2_InsuredMail},
      {"Международная отправка (таможня)", scenario3_International},
      {"Наложенный платёж", scenario4_CashOnDelivery},
      {"Полиморфизм (разные типы отправлений)", scenario5_Polymorphism},
      {"Демонстрация исключений", scenario6_Exceptions},
  };

  while (true) {
    std::cout << "\n    Почтовая служба\n";
    for (size_t i = 0; i < scenarios.size(); ++i)
      std::cout << "  " << (i + 1) << ". " << scenarios[i].first << "\n";
    std::cout << "  0. Выход\n> ";

    int choice = -1;
    std::cin >> choice;
    if (!std::cin || choice == 0)
      break;
    if (choice < 1 || choice > static_cast<int>(scenarios.size())) {
      std::cout << "Неверный пункт меню.\n";
      continue;
    }
    std::cout << "\n";
    scenarios[choice - 1].second();
    std::cout << "[сценарий завершён]\n";
  }
  return 0;
}