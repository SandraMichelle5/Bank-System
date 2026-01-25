#include <bits/stdc++.h>

using namespace std;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

class Helper {
public:
    static string getDate() {
        auto now = chrono::system_clock::now();
        time_t t = chrono::system_clock::to_time_t(now);
        tm *d = localtime(&t);
        string year = to_string(d->tm_year + 1900);
        string month = to_string(d->tm_mon + 1);
        if (month.size() == 1)month = '0' + month;
        string day = to_string(d->tm_mday);
        if (day.size() == 1)day = '0' + day;
        string date = year + '-' + month + '-' + day;
        return date;
    }

    static int showMenu(const vector<string> &choices) {
        cout << "\nMenu:\n";
        for (int ch = 0; ch < (int) choices.size(); ++ch) {
            cout << "\t" << ch + 1 << ": " << choices[ch] << "\n";
        }
        return readInt(1, choices.size());
    }

    static int showMenu(const vector<int> &choices) {
        cout << "\nMenu:\n";
        for (int ch = 0; ch < (int) choices.size(); ++ch) {
            cout << "\t" << ch + 1 << ": " << choices[ch] << "\n";
        }
        return readInt(1, choices.size());
    }

    static int readInt(int low, int high) {
        while (1) {
            cout << "\nEnter number in range " << low << " - " << high << ": ";
            int value;
            cin >> value;
            if (low <= value && value <= high)
                return value;
            cout << "ERROR: invalid number...Try again\n";
        }
    }

    static bool checkDate(const string &s) {
        // YYYY-MM-DD
        // 0123456789
        if (s.size() != 10 || s[4] != '-' || s[7] != '-')
            return 0;

        for (auto i: {0, 1, 2, 3, 5, 6, 8, 9})
            if (s[i] < '0' || s[i] > '9')
                return 0;
        int month = stoi(s.substr(5, 2));
        int day = stoi(s.substr(8, 2));
        if (month < 1 || month > 12) return 0;
        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return day >= 1 && day <= daysInMonth[month - 1];
    }

    int getYear(const string &d) {
        return stoi(d.substr(0, 4));
    }

    int getMonth(const string &d) {
        return stoi(d.substr(5, 2));
    }


    long long rngg(long long l, long long r) {
        return uniform_int_distribution<long long>(l, r)(rng);
    }

};

const int mod = 1e9 + 7, N = 1e6 + 10, P = 31;
const int mod2 = 1e9 + 9, P2 = 37;
long long pw[N], inv[N];
long long pw2[N], inv2[N];

int add(int a, int b, int m) {
    return (a + b) % m;
}

int mul(int a, int b, int m) {
    return 1LL * a * b % m;
}

int fp(int b, int p, int m) {
    if (!p)return 1;
    int temp = fp(b, p >> 1, m);
    temp = mul(temp, temp, m);
    if (p & 1)
        temp = mul(temp, b, m);
    return temp;
}

void pre() {
    pw[0] = 1, inv[0] = 1;
    pw2[0] = 1, inv2[0] = 1;
    int mul_inv = fp(P, mod - 2, mod);
    int mul_inv2 = fp(P2, mod2 - 2, mod2);
    for (int i = 1; i < N; i++) {
        pw[i] = mul(pw[i - 1], P, mod);
        inv[i] = mul(inv[i - 1], mul_inv, mod);
        pw2[i] = mul(pw2[i - 1], P2, mod2);
        inv2[i] = mul(inv2[i - 1], mul_inv2, mod2);
    }
}

struct Hash {
    vector<long long> pref;
    vector<long long> pref2;

    pair<long long, long long> hash;

    void set_hash(string &s) {
        pref = pref2 = vector<long long>(s.size() + 2);
        for (int i = 0; i < s.size(); i++) {
            pref[i + 1] = mul(s[i] - 'a' + 1, pw[i], mod);
            pref[i + 1] = add(pref[i], pref[i + 1], mod);
            pref2[i + 1] = mul(s[i] - 'a' + 1, pw2[i], mod2);
            pref2[i + 1] = add(pref2[i], pref2[i + 1], mod2);
        }
        hash = {pref[s.size()], pref2[s.size()]};
    }

    pair<long long, long long> get_hash() {
        return hash;
    }
};

//--------------------------------------------------------------------ACCOUNT---------------------------------------------------------------------
class Account {
protected:
    int AccNum;
    string NationalId;
    long long AccBalance = 0;

public:
    Account(int AccNum, string &NationalId) : AccNum(AccNum), NationalId(NationalId) {}

    virtual int MonthlyTransLimit() = 0;

    long long GetAccBalance() {
        return AccBalance;
    }

    void AddTOBalance(long long Amount) {
        AccBalance += Amount;
    }

    void removefromBalance(long long Amount) {
        AccBalance -= Amount;
    }

    int GetAccNum() {
        return AccNum;
    }
};

class CurrentAcc : public Account {

public:
    CurrentAcc(int AccNum, string &NationalId) : Account(AccNum, NationalId) {}

    int MonthlyTransLimit() override {
        return 100;
    }

};

class SavingAcc : public Account {

public:
    SavingAcc(int AccNum, string &NationalId) : Account(AccNum, NationalId) {}

    int MonthlyTransLimit() override {
        return 10;
    }
};

static int AccCounter = 0;

class AccountManager {
    unordered_map<int, CurrentAcc *> CurAcc;
    unordered_map<int, SavingAcc *> SaveAcc;
    map<int, string> exist;
    double interstRate = 0.1;
    vector<int> ac;
    Helper h;
public:

    void AddCurAcc(string id) {
        AccCounter++;
        CurrentAcc *CA = new CurrentAcc(AccCounter, id);
        cout << "New Current account has been created.\n";
        CurAcc[AccCounter] = CA;
        exist[AccCounter] = id;
        ac.push_back(AccCounter);
    }

    void AddSavingAcc(string id) {
        AccCounter++;
        SavingAcc *SA = new SavingAcc(AccCounter, id);
        cout << "New Saving account has been created.\n";
        SaveAcc[AccCounter] = SA;
        exist[AccCounter] = id;
        ac.push_back(AccCounter);
    }

    int ShowAccoounts() {
        cout << "Choose account number:\n";
        return h.showMenu(ac);
    }

    Account *GetAcc(int accNum) {
        if (SaveAcc.count(accNum))return SaveAcc[accNum];
        else return CurAcc[accNum];
    }

    bool Check(int accNum, string Id) {
        if (exist.count(accNum) && exist[accNum] == Id) {
            return 1;
        }
        cout << "Account doesn't exist with the given Id.\n";
        return 0;
    }

    void ApplyInterest(int num_of_months) {
        for (auto &acc: SaveAcc) {
            long long accBalance = acc.second->GetAccBalance();
            acc.second->AddTOBalance(ceil(accBalance * interstRate) * num_of_months);
        }
    }

    ~AccountManager() {
        for (auto acc: CurAcc) {
            delete acc.second;
        }
        for (auto acc: SaveAcc) {
            delete acc.second;
        }
    }
};

//--------------------------------------------------------CARD-----------------------------------------------------------------
class Card {
protected:
    string CardNum;
    string Cvv;
    Account *ac;
    Hash hs;
    pair<long long, long long> hashed_pass;
    bool pass = 0;
public:
    Card() {}

    Card(string CardNum, string Cvv, Account *ac) : CardNum(CardNum), Cvv(Cvv), ac(ac) {}

    void SetPass(string Hpass) {
        if (!pass) {
            hs.set_hash(Hpass);
            hashed_pass = hs.get_hash();
            cout << "Password has been set successfully.\n";
        } else {
            cout << "Password was already set.\n";
        }
        pass = 1;
    }

    bool checkPass(string password) {
        Hash tmp;
        tmp.set_hash(password);
        return tmp.get_hash() == hashed_pass;
    }

    long long AccBalance() const {
        return ac->GetAccBalance();
    }

    void AddToBalance(long long Amount) const {
        ac->AddTOBalance(Amount);
    }

    void RemoveFromBalance(long long Amount) const {
        ac->removefromBalance(Amount);
    }

    virtual string CardType() = 0;

    virtual long long CalcWithdrawFee(long long Amount) = 0;

    virtual ~Card() {}

};

class VisaCard : public Card {

public:
    VisaCard(string CardNum, string Cvv, Account *ac) : Card(CardNum, Cvv, ac) {}


    string CardType() override {
        return "Visa";
    }

    long long CalcWithdrawFee(long long Amount) override {
        return ceil(Amount * 0.1);
    }

};

class MasterCard : public Card {
public:
    MasterCard(string CardNum, string Cvv, Account *ac) : Card(CardNum, Cvv, ac) {}

    string CardType() override {
        return "Master";
    }

    long long CalcWithdrawFee(long long Amount) override {
        return ceil(Amount * 0.2);
    }

};

class CardIssur {
    Helper h;
public:
    string GenerateCardNum() {
        return to_string(h.rngg(1000000000000000, 9999999999999999));
    }

    string GenerateCVV() {
        return to_string(h.rngg(100, 999));
    }

};

class CardManager {
    Helper h;
    unordered_map<string, bool> reservedCardNums;
    unordered_map<string, Card *> cards;
    vector<string> cardnum;
    CardIssur cI;
public:

    Card *IssueVisa(Account *acc) {
        string cn, cvv;
        while (1) {
            cn = cI.GenerateCardNum();
            cvv = cI.GenerateCVV();
            if (!reservedCardNums.count(cn)) {
                break;
            }
        }
        cout << "New visa card has been created.\n";
        Card *c = new VisaCard(cn, cvv, acc);
        cards[cn] = c;
        reservedCardNums[cn] = 1;
        cardnum.push_back(cn);
        return c;
    }

    Card *IssueMaster(Account *acc) {
        string cn, cvv;
        while (1) {
            cn = cI.GenerateCardNum();
            cvv = cI.GenerateCVV();
            if (!reservedCardNums.count(cn)) {
                break;
            }
        }
        Card *c = new MasterCard(cn, cvv, acc);
        cards[cn] = c;
        cout << "New master card has been created.\n";
        reservedCardNums[cn] = 1;
        cardnum.push_back(cn);
        return c;
    }

    bool Check(string cardNum, string pass) {
        if (!reservedCardNums.count(cardNum) || !cards[cardNum]->checkPass(pass)) {
            cout << "invalid card num or password, try again.\n";
            return 0;
        }
        return 1;
    }

    string showCards() {
        cout << "Here's your cards numbers:\n";
        return cardnum[(h.showMenu(cardnum)) - 1];
    }

    Card *GetCard(string cardNum) {
        return cards[cardNum];
    }

    ~CardManager() {
        for (auto &c: cards) {
            delete c.second;
        }
    }

};

class CardService {


public:
    void DepositMoney(Card *c, long long Amount) {
        c->AddToBalance(Amount);
    }

    bool WithdrawMoney(Card *c, long long Amount) {
        long long total = Amount + c->CalcWithdrawFee(Amount);
        if (total <= c->AccBalance()) {
            c->RemoveFromBalance(total);
            return true;
        } else {
            cout << "Can't afford the desired money\n";
            return false;
        }
    }

};


//--------------------------------------------------------------------Transaction---------------------------------------------------------------------
static int Trans_id = 1;

class Transaction {
    Helper h;
    string Date = h.getDate();
    int transId = Trans_id;
    long long transAmount;
    string transType;
public:
    Transaction(const long long &TransactedAmount, const string &TransType) :
            transAmount(TransactedAmount), transType(TransType) {}

    string getTransType() const {
        return transType;
    }

    string getDate() const {
        return Date;
    }

    int getId() const {
        return transId;
    }

    long long getTransAmount() const {
        return transAmount;
    }

};


class TransactService {
    unordered_map<string, vector<Transaction>> CardTrans;
public:

    void AddTrans(const string &cardNum, const Transaction &T) {
        CardTrans[cardNum].push_back(T);
        cout << "Transaction completed successfully.\n";
        Trans_id++;
    }

    void showTransactions(const string &cardNum) {
        if (!CardTrans.count(cardNum) || CardTrans[cardNum].empty()) {
            cout << "No transactions found for this card.\n";
            return;
        }

        int cnt = 1;
        for (const auto &t: CardTrans[cardNum]) {
            cout << cnt++ << ") " << t.getTransType()
                 << " | Amount: " << t.getTransAmount()
                 << " | Date: " << t.getDate()
                 << " | Transaction ID: " << t.getId()
                 << "\n";
        }
    }


};

//------------------------------------------------------------------------------------------------------------------------------------------

class User {
    string firstName, lastName;
    string NationalId;
    vector<Card *> Cards;
public:
    User(const string &NationalId, const string &first, const string &last) : NationalId(NationalId), firstName(first),
                                                                              lastName(last) {}

    string GetNationalId() const {
        return NationalId;
    }

    void AddCard(Card *card) {
        Cards.push_back(card);
    }


};

class UserManger {
    unordered_map<string, User *> users;
public:
    void createUser(const string &nationalId, const string &firstName, const string &lastName) {
        User *u = new User(nationalId, firstName, lastName);
        users[nationalId] = u;
    }

    bool check(const string &nationalId) {
        if (users.count(nationalId)) {
            return 1;
        }
        return 0;
    }

    User *getUser(const string &nationalId) {
        return users[nationalId];
    }

    ~UserManger() {
        for (auto &u: users)
            delete u.second;
    }

};

class BankSystem {

    UserManger UManager;
    AccountManager AManger;
    CardManager CManager;
    CardService cs;
    TransactService ts;
    User *u;
    vector<string> options;
    Helper h;
    string LastInterstUpdated = h.getDate();

    void ApplyMonthlyInterest() {
        string date = h.getDate();
        int months = monthsDiff(LastInterstUpdated, date);
        AManger.ApplyInterest(months);
    }

    int monthsDiff(const string &d1, const string &d2) {
        int y1 = h.getYear(d1);
        int m1 = h.getMonth(d1);
        int y2 = h.getYear(d2);
        int m2 = h.getMonth(d2);
        int val = (y2 - y1) * 12 + (m2 - m1);
        string tmp = d2;
        tmp[tmp.size() - 2] = '0';
        tmp[tmp.size() - 1] = '1';
        LastInterstUpdated = tmp;
        return val;
    }

    void CreateUser() {
        string nationalId, FirstName, LastName;
        cout << "Please enter your first name.\n";
        cin >> FirstName;
        cout << "Please enter your last name.\n";
        cin >> LastName;
        cout << "Please enter your national Id.\n";
        cin >> nationalId;

        UManager.createUser(nationalId, FirstName, LastName);
        u = UManager.getUser(nationalId);
    }

    void CreateAcc() {
        cout << "Please enter Account type\n";
        options = {"Saving Account", "Current Account"};
        int ch = h.showMenu(options);
        if (ch == 1) {
            AManger.AddSavingAcc(u->GetNationalId());
        } else AManger.AddCurAcc(u->GetNationalId());
    }

    void CreateCard() {

        Account *ac;
        while (1) {
            int AccNum = AManger.ShowAccoounts();
            if (AManger.Check(AccNum, u->GetNationalId())) {
                ac = AManger.GetAcc(AccNum);
                break;
            }
            cout << "No exising account found.\n";
        }
        cout << "Please select card type.\n";

        options = {"Visa Card", "Master Card"};
        int ch = h.showMenu(options);
        Card *c;
        if (ch == 1) {
            c = CManager.IssueVisa(ac);
            cout << "please set your card password.\n";
            string pass;
            cin >> pass;
            c->SetPass(pass);
            u->AddCard(c);
        } else {
            c = CManager.IssueMaster(ac);
            cout << "please set your card password.\n";
            string pass;
            cin >> pass;
            c->SetPass(pass);
            u->AddCard(c);
        }
    }

    void WithDraw() {
        Card *c;
        string cardNum;
        while (1) {
            cout << "Please enter card Number.\n";
            cardNum = CManager.showCards();
            string pass;
            cout << "Please enter card password.\n";
            cin >> pass;
            if (CManager.Check(cardNum, pass)) {
                c = CManager.GetCard(cardNum);
                break;
            }
        }
        cout << "Enter the amount.\n";
        int amount;
        cin >> amount;
        if (cs.WithdrawMoney(c, amount)) {
            Transaction t(amount, "Withdraw");
            ts.AddTrans(cardNum, t);
        }

    }

    void Deposit() {
        Card *c;
        string cardNum;
        while (1) {
            cout << "Please enter card Number.\n";
            cardNum = CManager.showCards();
            string pass;
            cout << "Please enter card password.\n";
            cin >> pass;
            if (CManager.Check(cardNum, pass)) {
                c = CManager.GetCard(cardNum);
                break;
            }
        }
        cout << "Enter the amount.\n";
        int amount;
        cin >> amount;
        Transaction t(amount, "Deposit");
        ts.AddTrans(cardNum, t);
        cs.DepositMoney(c, amount);
    }

    void showTransaction() {
        string cardNum;
        while (1) {
            cout << "Please enter card Number.\n";
            cardNum = CManager.showCards();
            string pass;
            cout << "Please enter card password.\n";
            cin >> pass;
            if (CManager.Check(cardNum, pass)) {
                break;
            }
        }
        cout << "\nTransaction History for Card " << cardNum << ":\n";
        ts.showTransactions(cardNum);
    }

public:
    void Start() {
        ApplyMonthlyInterest();

        options = {"New User", "Exist User"};
        while (1) {
            int ch = h.showMenu(options);
            if (ch == 1) {
                CreateUser();
                break;
            } else {
                string nationalId;
                cout << "Please enter your national Id.\n";
                cin >> nationalId;
                if (UManager.check(nationalId)) {
                    u = UManager.getUser(nationalId);
                    break;
                }
                cout << "No existing User.\n";
            }

        }
        while (1) {
            options = {"Create account", "Create card", "Deposit", "Withdraw", "Show my transactions", "Exit"};
            int choice = h.showMenu(options);
            if (choice == 1)
                CreateAcc();
            else if (choice == 2)
                CreateCard();
            else if (choice == 3)
                Deposit();
            else if (choice == 4)
                WithDraw();
            else if (choice == 5)
                showTransaction();
            else break;
        }
    }

    ~BankSystem() {}
};


int main() {
    pre();
    BankSystem bs;
    bs.Start();

    return 0;
}
