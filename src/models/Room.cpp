#include <Nhatro.h>
using namespace std;

ull Room::electricUnitPrice100 = 2000;
ull Room::electricUnitPrice200 = 2500;
ull Room::electricUnitPrice300 = 3000;
ull Room::waterUnitPrice = 5000;
ull Room::internetCost = 50000;
ull Room::trashCost = 7000;
ull Room::serviceCost = 50000;

Room::Room(const string& id,const string& name,int capacity,int floor) 
    : id(id), name(name) , capacity(capacity) , floor(floor)
{} 
Room::~Room(){}

// ===============================
//             GETTER
// ===============================

bool Room::IsRented() const
{
    return !tenants.empty();
}
bool Room::IsFull() const
{
    return GetTenantCount() >= this->capacity;
}
bool Room::IsSingleGender(Gender& gen) const
{
    if (!this->IsRented()) return false;
    bool singleGender = true;
    for (int i=1; i<this->tenants.size(); i++) {
        if (this->tenants[i]->GetGender() != this->tenants[i-1]->GetGender()) {
            singleGender = false;
            break;
        }
    }
    gen = this->tenants.back()->GetGender();
    return singleGender;
}
int Room::GetTenantCount() const
{
    return tenants.size();
}
const std::string& Room::GetId() const
{
    return this->id;
}
const std::string& Room::GetName() const
{
    return this->name;
}
int Room::GetCapacity() const
{
    return this->capacity;
}
int Room::GetFloor() const
{
    return this->floor;
}
Date Room::GetDate() const
{
    return this->rentedDate;
}
Tenant* Room::GetRoomLeader() const
{
    return this->roomLeader;
}
const Furnishing* Room::GetFurnishing(const string& id) const
{
    for (const auto& item : this->furnishings) {
        if (id == item.id) return const_cast<Furnishing*>(&item);
    }
    return nullptr;
}
const List<Furnishing>& Room::GetFurnishings() const
{
    return this->furnishings;
}
const List<Tenant*>& Room::GetTenants() const
{
    return this->tenants;
}
const List<MonthlyBill>& Room::GetMonthlyBills() const
{
    return this->monthlyBills;
}
const List<Damage>& Room::GetDamages() const
{
    return this->damages;
}
ull Room::GetPrepaid() const
{
    return this->prepaid;
}
ull Room::GetRentPrice()  const
{
    return this->rentPrice;
}
ull Room::GetOldElectricIndex() const
{
    return this->oldElectricIndex;
}
ull Room::GetNewElectricIndex() const
{
    return this->newElectricIndex;
}
ull Room::GetOldWaterIndex() const
{
    return this->oldWaterIndex;
}
ull Room::GetNewWaterIndex() const
{
    return this->newWaterIndex;
}
bool Room::IsElectricEditable() const
{
    if (this->monthlyBills.empty()) return true;
    return this->oldElectricIndex >= this->monthlyBills.back().newElectricIndex;
}
bool Room::IsWaterEditable() const
{
    if (this->monthlyBills.empty()) return true;
    return this->oldWaterIndex >= this->monthlyBills.back().newWaterIndex;
}

// ===============================
//             SETTER
// ===============================

void Room::SetRentPrice(const ull& newPrice)
{
    this->rentPrice = newPrice;
}
void Room::SetCapacity(int capacity)
{
    if(capacity>0 && capacity >=this->GetTenantCount())
    { 
        this->capacity = capacity;
    }
}
void Room::SetId(const string& id)
{
    this->id = id;
}
void Room::SetName(const string& name)
{
    this->name = name;
}
void Room::SetFloor(int floor)
{
    if (floor > 0) this->floor = floor;
}
void Room::SetPrepaid(const ull& prepaid)
{
    this->prepaid = prepaid;
}
void Room::SetDate(const Date& d)
{
    this->rentedDate = d;
}
void Room::SetRoomLeader(Tenant* t)
{
    if(t == nullptr)
    {
        this->roomLeader = nullptr;
        throw runtime_error("Khong ton tai du lieu nguoi dai dien!");
    }

    if (this->roomLeader == t) return;

    if(find(this->tenants.begin(),this->tenants.end(),t) != this->tenants.end())
    {
        this->roomLeader = t;
    }
}
void Room::SetElectricUnitPrice(const ull& p)
{
    Room::electricUnitPrice100 = p;
    Room::electricUnitPrice200 = Room::electricUnitPrice100 + 500;
    Room::electricUnitPrice300 = Room::electricUnitPrice200 + 500;
}
void Room::SetWaterUnitPrice(const ull& p)
{
    Room::waterUnitPrice = p;
}
void Room::SetInternetCost(const ull& p)
{
    Room::internetCost = p;
}
void Room::SetTrashCost(const ull& p)
{
    Room::trashCost = p;
}
void Room::SetServiceCost(const ull& p)
{
    Room::serviceCost = p;
}
void Room::SetElectricIndex(const ull& index)
{
    if (index < this->newElectricIndex) 
        throw runtime_error("Chi so dien moi khong duoc nho hon chi so cu: " + to_string(this->newElectricIndex));
    this->oldElectricIndex = this->newElectricIndex;
    this->newElectricIndex = index;
}
void Room::SetWaterIndex(const ull& index)
{
    if (index < this->newWaterIndex) 
        throw runtime_error("Chi so nuoc moi khong duoc nho hon chi so cu: " + to_string(this->newWaterIndex));
    this->oldWaterIndex = this->newWaterIndex;
    this->newWaterIndex = index;
}
void Room::EditElectricIndex(const ull& index)
{
    if (!this->IsElectricEditable()) throw runtime_error("Khong duoc sua chi so dien");
    if (index < this->oldElectricIndex) 
        throw runtime_error("Chi so dien moi khong duoc nho hon chi so cu: " + to_string(this->oldElectricIndex));
    this->newElectricIndex = index;
}
void Room::EditWaterIndex(const ull& index)
{
    if (!this->IsWaterEditable()) throw runtime_error("Khong duoc sua chi so nuoc");
    if (index < this->oldWaterIndex) 
        throw runtime_error("Chi so nuoc moi khong duoc nho hon chi so cu: " + to_string(this->oldWaterIndex));
    this->newWaterIndex = index;
}


// ===============================
//       ADD-REMOVE-UPDATE
// ===============================


void Room::AddTenant(Tenant* t)
{
    if(t == nullptr) throw runtime_error("Khong ton tai du lieu nguoi thue!");

    if(this->IsFull()) throw runtime_error("Phong da day!");

    if(find(this->tenants.begin(),this->tenants.end(),t) != this->tenants.end()) 
        throw runtime_error("Nguoi thue nay da co trong phong!");

    this->tenants.push_back(t);
    if(this->roomLeader == nullptr) this->roomLeader = t;
    t->SetRoom(this);
}
void Room::RemoveTenant(Tenant* t)
{
    auto i = find(this->tenants.begin(), this->tenants.end(), t);
    if(i == this->tenants.end()) throw runtime_error("Nguoi thue nay khong co trong phong!");

    this->tenants.erase(i);

    if(this->roomLeader == t)
    {
        if(tenants.empty()) 
            this->roomLeader = nullptr;
        else
            this->roomLeader = tenants.front();
    }

    t->SetRoom(nullptr);
    
    if (!this->IsRented()) this->rentedDate = Nhatro::today;
}

void Room::AddFurnishing(Furnishing f)
{
    if (f.id.empty()) {
        f.id = this->id;
        if (this->furnishings.empty()) f.id += "001";
        else {
            string currId = postsub(3, this->furnishings.back().id);
            f.id += ++currId;
        }
    }
    this->furnishings.push_back(f);
}
void Room::RemoveFurnishing(Furnishing* f)
{
    if (f == nullptr) throw runtime_error("Khong ton tai du lieu do dung!");
    bool belongsToRoom = false;
    for (const auto& furnishing : this->furnishings) {
        if (&furnishing == f) {
            belongsToRoom = true;
            break;
        }
    }
    if (!belongsToRoom) throw runtime_error("Do dung khong thuoc phong nay!");

    for (const auto& damage : this->damages) {
        if (damage.furnId == f->id)
            throw runtime_error("Do dung co bao hong, khong the xoa!");
    }
    this->furnishings.erase(f);
}

void Room::AddDamage(const Damage& dam)
{
    if (dam.furnId.empty())
        throw runtime_error("Bao hong phai gan voi do dung!");
    if (this->GetFurnishing(dam.furnId) == nullptr)
        throw runtime_error("Do dung khong thuoc phong nay!");

    Damage newDam = dam;
    newDam.room = this;
    this->damages.push_back(newDam);
}
const Furnishing* Damage::GetFurnishing() const
{
    if (this->room == nullptr) return nullptr;
    return this->room->GetFurnishing(this->furnId);
}
void Room::RemoveDamage(Damage* dam)
{
    this->damages.erase(dam);
}

// ===============================
//              BILL
// ===============================

void Room::CreateBill(const Month& month)
{
    if (!(this->monthlyBills.empty()) && month <= this->monthlyBills.back().month) return;
    if (!this->monthlyBills.empty() && (this->oldElectricIndex < this->monthlyBills.back().newElectricIndex 
        || this->oldWaterIndex < this->monthlyBills.back().newWaterIndex)) throw this->id;

    MonthlyBill bill{};
    bill.room = this;
    bill.month = month;
    bill.rentCost = this->calcRent();
    int n = this->GetTenantCount();
    bill.trashCost = Room::trashCost * n;
    bill.wifiCost = Room::internetCost;
    bill.serviceCost = Room::serviceCost * n;

    bill.damageCost = 0;
    for(const auto& d : this->damages)
        if(month == d.date) bill.damageCost += d.compen;

    bill.oldElectricIndex = this->oldElectricIndex;
    bill.newElectricIndex = this->newElectricIndex;
    ull sodien = bill.newElectricIndex - bill.oldElectricIndex;
    bill.electricCost = 0;
    if(sodien <= 100) bill.electricCost += sodien * Room::electricUnitPrice100;
    else {
        bill.electricCost += 100 * Room::electricUnitPrice100;
        sodien -= 100;
        if(sodien <= 100) bill.electricCost += sodien * Room::electricUnitPrice200;
        else {
            bill.electricCost += 100 * Room::electricUnitPrice200;
            sodien -= 100;
            bill.electricCost += sodien * Room::electricUnitPrice300;
        }
    }

    bill.oldWaterIndex = this->oldWaterIndex;
    bill.newWaterIndex = this->newWaterIndex;
    bill.waterCost = (bill.newWaterIndex - bill.oldWaterIndex) * Room::waterUnitPrice;

    bill.totalCost = bill.rentCost + bill.serviceCost + bill.trashCost + bill.wifiCost
                    + bill.electricCost + bill.waterCost + bill.damageCost;
    
    bill.isPaid = false;
    this->monthlyBills.push_back(bill);
}
void Room::AddBill(MonthlyBill bill)
{
    if (!this->monthlyBills.empty() && bill.month <= this->monthlyBills.back().month) 
        throw runtime_error("Chi duoc them hoa don sau thang " 
            + to_string(this->monthlyBills.back().month));

    bill.room = this;
    this->monthlyBills.push_back(bill);
}
void Room::RemoveBill(const Month& month)
{
    int index = this->GetBillIndex(month);
    if (index == -1) return;
    if (this->monthlyBills[index].isPaid) return;
    this->monthlyBills.erase(this->monthlyBills.begin() + index);
}
void Room::UpdateBill(const MonthlyBill& bill)
{
    int index = this->GetBillIndex(bill.month);
    if (index == -1) throw runtime_error("Khong ton tai hoa don thang " + to_string(bill.month));

    this->monthlyBills[index] = bill;
    this->monthlyBills[index].room = this;
}
MonthlyBill* Room::GetBill(const Month& m) const
{
    int index = this->GetBillIndex(m);
    if (index == -1) return nullptr;
    return const_cast<MonthlyBill*>(&this->monthlyBills[index]);
}
int Room::GetBillIndex(const Month& m) const
{
    if (this->monthlyBills.empty()) return -1;

    int left = 0, right = this->monthlyBills.size() - 1;
    while (left <= right) {
        int mid = (left + right) >> 1;
        if (this->monthlyBills[mid].month == m) return mid;
        else if (this->monthlyBills[mid].month < m) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
ull Room::GetDebt() const
{
    ull debt = 0;
    for(const auto& b : monthlyBills)
    {
        if(!b.isPaid) debt += b.totalCost;  
    }
    return debt;
}