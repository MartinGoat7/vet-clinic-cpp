#include "Visit.h"

using namespace std;

Visit::Visit(){
    date = "";
    diagnosis = "";
    services = "";
    price = 0.0;
    treatment = "";
    petMicrochip = "";
}

Visit::Visit(const string& Idate,
             const string& Idiagnosis,
             double Iprice){

    date = Idate;
    diagnosis = Idiagnosis;
    if (Iprice>=0.0){
        price = Iprice;
    } else {price = 0.0; }

    services = "";
    treatment = "";
    petMicrochip = "";
}

Visit::Visit(const string& Idate,
             const string& Idiagnosis,
             const string& Iservices,
             double Iprice,
             const string& Itreatment,
             const string& IpetMicrochip) {

    date = Idate;
    diagnosis = Idiagnosis;
    services = Iservices;
    if (Iprice>=0.0){
        price = Iprice;
    } else {price = 0.0; }
    treatment = Itreatment;
    petMicrochip = IpetMicrochip;
}


string Visit::getDate() const { return date; }
string Visit::getDiagnosis() const { return diagnosis; }
string Visit::getServices() const { return services; }
double Visit::getPrice() const { return price; }
string Visit::getTreatment() const { return treatment; }
string Visit::getPetMicrochip() const { return petMicrochip; }


void Visit::setDate(const string& newDate) {
    if (!newDate.empty()) {
        date = newDate;
    }
}

void Visit::setDiagnosis(const string& newDiagnosis) {
    if (!newDiagnosis.empty()) {
        diagnosis = newDiagnosis;
    }
}

void Visit::setServices(const string& newServices) {
    services = newServices;
}

void Visit::setPrice(double newPrice) {
    if (newPrice >= 0.0) {
        price = newPrice;
    }
}

void Visit::setTreatment(const string& newTreatment) {
    treatment = newTreatment;
}

void Visit::setPetMicrochip(const string& newMicrochip) {
    if (!newMicrochip.empty()) {
        petMicrochip = newMicrochip;
    }
}

ostream& operator<<(ostream& os, const Visit& visit) {
    os << "=== Visit Record ===\n"
       << "Date: " << visit.date << "\n"
       << "Pet Microchip: " << visit.petMicrochip << "\n"
       << "Diagnosis: " << visit.diagnosis << "\n"
       << "Services: " << visit.services << "\n"
       << "Treatment: " << visit.treatment << "\n"
       << "Price: " << visit.price;
    return os;
}
