#pragma once
#ifndef TRANSMAP_H
#define TRANSMAP_H

#include <iostream>
#include <stdexcept>
using namespace std;

class TransMap
{
private:

public:
    void addCityFromFile(const string& file_name);
    void addCity(const string& city_name);
    void eraseCity(const string& city_name);
    
    void addLineFromFile(const string& file_name);
    void addLine();
    void eraseLine();

    void showAllCities();
    void showAllLines();
    void shortestTimeLine();
    void minimalCostLine();
    void leastShiftLine();

};

#endif // TRANSMAP_H