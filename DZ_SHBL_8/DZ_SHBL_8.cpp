#include <iostream>
#include <string>
#include <memory>
using namespace std;

class Beverage {
public:
    virtual string GetDescription() const = 0;
    virtual double Cost() const = 0;
    virtual ~Beverage() = default;
};

class EspressoTonic : public Beverage {
public:
    string GetDescription() const override { return "Эспрессо-тоник"; }
    double Cost() const override { return 650; }
};

class MatchaLatte : public Beverage {
public:
    string GetDescription() const override { return "Матча-латте"; }
    double Cost() const override { return 700; }
};

class Cocoa : public Beverage {
public:
    string GetDescription() const override { return "Горячее какао"; }
    double Cost() const override { return 500; }
};

class HibiscusTea : public Beverage {
public:
    string GetDescription() const override { return "Чай каркаде"; }
    double Cost() const override { return 450; }
};

class BeverageDecorator : public Beverage {
protected:
    shared_ptr<Beverage> drink;
public:
    BeverageDecorator(shared_ptr<Beverage> b) : drink(b) {}
};

class SoyMilk : public BeverageDecorator {
public:
    SoyMilk(shared_ptr<Beverage> b) : BeverageDecorator(b) {}
    string GetDescription() const override { return drink->GetDescription() + " + Соевое молоко"; }
    double Cost() const override { return drink->Cost() + 120; }
};

class VanillaSyrup : public BeverageDecorator {
public:
    VanillaSyrup(shared_ptr<Beverage> b) : BeverageDecorator(b) {}
    string GetDescription() const override { return drink->GetDescription() + " + Ванильный сироп"; }
    double Cost() const override { return drink->Cost() + 100; }
};

class IceCream : public BeverageDecorator {
public:
    IceCream(shared_ptr<Beverage> b) : BeverageDecorator(b) {}
    string GetDescription() const override { return drink->GetDescription() + " + Шарик мороженого"; }
    double Cost() const override { return drink->Cost() + 150; }
};

class AlmondMilk : public BeverageDecorator {
public:
    AlmondMilk(shared_ptr<Beverage> b) : BeverageDecorator(b) {}
    string GetDescription() const override { return drink->GetDescription() + " + Грудное молоко"; }
    double Cost() const override { return drink->Cost() + 130; }
};

class Mint : public BeverageDecorator {
public:
    Mint(shared_ptr<Beverage> b) : BeverageDecorator(b) {}
    string GetDescription() const override { return drink->GetDescription() + " + Мята"; }
    double Cost() const override { return drink->Cost() + 70; }
};

void TestBeverage() {
    shared_ptr<Beverage> order = make_shared<EspressoTonic>();
    order = make_shared<VanillaSyrup>(order);
    order = make_shared<IceCream>(order);
    cout << order->GetDescription() << " = " << order->Cost() << " тенге" << endl;

    shared_ptr<Beverage> order2 = make_shared<MatchaLatte>();
    order2 = make_shared<SoyMilk>(order2);
    order2 = make_shared<Mint>(order2);
    cout << order2->GetDescription() << " = " << order2->Cost() << " тенге" << endl;

    shared_ptr<Beverage> order3 = make_shared<HibiscusTea>();
    order3 = make_shared<AlmondMilk>(order3);
    cout << order3->GetDescription() << " = " << order3->Cost() << " тенге" << endl;
}

class IPaymentProcessor {
public:
    virtual void ProcessPayment(double amount) = 0;
    virtual ~IPaymentProcessor() = default;
};

class PayPalPaymentProcessor : public IPaymentProcessor {
public:
    void ProcessPayment(double amount) override {
        cout << "Оплата через PayPal успешно списано " << amount << " тенге" << endl;
    }
};

class StripePaymentService {
public:
    void MakeTransaction(double totalAmount) {
        cout << "Платёж через Stripe выполнена операция на " << totalAmount << " тенге" << endl;
    }
};

class StripePaymentAdapter : public IPaymentProcessor {
    StripePaymentService service;
public:
    void ProcessPayment(double amount) override {
        service.MakeTransaction(amount);
    }
};

class KaspiPayService {
public:
    void CompletePayment(double value) {
        cout << "Платёж через Kaspi сумма " << value << " тенге успешно оплачена" << endl;
    }
};

class KaspiPayAdapter : public IPaymentProcessor {
    KaspiPayService kaspi;
public:
    void ProcessPayment(double amount) override {
        kaspi.CompletePayment(amount);
    }
};

void TestPayments() {
    IPaymentProcessor* paypal = new PayPalPaymentProcessor();
    IPaymentProcessor* stripe = new StripePaymentAdapter();
    IPaymentProcessor* kaspi = new KaspiPayAdapter();

    paypal->ProcessPayment(1500);
    stripe->ProcessPayment(2750);
    kaspi->ProcessPayment(3400);

    delete paypal;
    delete stripe;
    delete kaspi;
}

int main() {
    TestBeverage();
    TestPayments();
    return 0;
}
