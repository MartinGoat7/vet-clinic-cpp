#ifndef VISIT_H_INCLUDED
#define VISIT_H_INCLUDED

#include <string>
#include <iostream>

class Visit{
private:
    std::string date;
    std::string diagnosis;
    std::string services;
    double price;
    std::string treatment;
    std::string petMicrochip;
public:
    //constructors
    Visit();
    Visit(const std::string& date,
          const std::string& diagnosis,
          double price);
    Visit(const std::string& date,
          const std::string& diagnosis,
          const std::string& services,
          double price,
          const std::string& treatment,
          const std::string& petMicrochip);

    //getters
    std::string getDate() const;
    std::string getDiagnosis() const;
    std::string getServices() const;
    double getPrice() const;
    std::string getTreatment() const;
    std::string getPetMicrochip() const;

    //setters
    void setDate(const std::string& date);
    void setDiagnosis(const std::string& diagnosis);
    void setServices(const std::string& services);
    void setPrice(double price);
    void setTreatment(const std::string& treatment);
    void setPetMicrochip(const std::string& petMicrochip);


    friend std::ostream& operator<<(std::ostream& os, const Visit& visit);
};

#endif // VISIT_H_INCLUDED
