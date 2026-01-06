#include "instruments.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#pragma comment(lib, "winmm.lib")
#include <windows.h> 
#include <mmsystem.h> 

Altimeter::Altimeter(const Aircraft& aircraft) : aircraft(aircraft) {}

void Altimeter::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Barometric Altitude: --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Barometric Altitude: " << std::fixed << std::setprecision(0) << aircraft.getAltitude() << " ft" << std::endl;
}

RadarAltimeter::RadarAltimeter(const Aircraft& aircraft) : aircraft(aircraft) {}

void RadarAltimeter::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Radar Altitude:      --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Radar Altitude:      " << std::fixed << std::setprecision(0) << aircraft.getRadarAltitude() << " ft AGL" << std::endl;
}

AirspeedIndicator::AirspeedIndicator(const Aircraft& aircraft) : aircraft(aircraft) {}

void AirspeedIndicator::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Airspeed:            --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Airspeed:            " << std::fixed << std::setprecision(0) << aircraft.getAirspeed() << " kts" << std::endl;
}

AoAIndicator::AoAIndicator(const Aircraft& aircraft) : aircraft(aircraft) {}

void AoAIndicator::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Angle of Attack:     --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Angle of Attack:     " << std::fixed << std::setprecision(1) << aircraft.getAoA() << " deg" << std::endl;
}

EnergyInstrument::EnergyInstrument(const Aircraft& aircraft) : aircraft(aircraft) {}

void EnergyInstrument::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Energy:              --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Energy:              " << std::fixed << std::setprecision(1) << aircraft.getEnergy() << "%" << std::endl;
}

ThrustInstrument::ThrustInstrument(const Aircraft& aircraft) : aircraft(aircraft) {}

void ThrustInstrument::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "Thrust:              --- ERROR ---" << std::endl;
        return;
    }
    std::cout << "Thrust:              " << std::fixed << std::setprecision(1) << aircraft.getThrust() << "%" << std::endl;
}

WarningSystem::WarningSystem(const Aircraft& aircraft) : aircraft(aircraft) {}

void WarningSystem::display() const {
    if (aircraft.isCrashed()) {
        std::cout << "\n!!! AIRCRAFT CRASHED !!!" << std::endl;
        return;
    }

    if (aircraft.getAltitude() > Aircraft::altitudeCeiling) {
        std::cout << "\n!! HIGH ALTITUDE WARNING !!" << std::endl;
    }

    if (aircraft.areEnginesOff()) {
        if (aircraft.isRestartingEngines()) {
            std::cout << "\n>> ENGINE RESTARTING <<" << std::endl;
        } else {
            std::cout << "\n!!! ENGINE SHUTDOWN !!!" << std::endl;
        }
    }

    if (aircraft.isStalled()) {
        std::cout << "\n!!! STALL WARNING !!!" << std::endl;
    } else if (aircraft.getEnergy() < 20) {
        std::cout << "\n!! LOW ENERGY !!" << std::endl;
    }

    if (aircraft.getRadarAltitude() < 1000) {
        std::cout << "\n!!! TERRAIN, TERRAIN !!!" << std::endl;
    }
}

ArtificialHorizon::ArtificialHorizon(const Aircraft& aircraft) : aircraft(aircraft) {}

void ArtificialHorizon::display() const {
    std::cout << "\n--- Artificial Horizon ---" << std::endl;
    if (aircraft.isCrashed()) {
        std::cout << "        --- ERROR ---" << std::endl;
        return;
    }

    int width = 30;
    int height = 7;
    double aoa = aircraft.getAoA();

    // Normalize AoA to a range within the display height
    int horizonLevel = height / 2 - static_cast<int>(aoa / 5.0);

    for (int i = 0; i < height; ++i) {
        std::cout << "|";
        for (int j = 0; j < width; ++j) {
            char symbol = ' ';
            if (i < horizonLevel) {
                symbol = '~'; // Sky
            } else if (i > horizonLevel) {
                symbol = '#'; // Ground
            } else {
                symbol = '_'; // Horizon
            }

            // Draw aircraft symbol in the middle
            if (i == height / 2 && (j > width/2 - 3 && j < width/2 + 3) ) {
                 std::cout << "-v-";
                 j+=2;
            } else {
                std::cout << symbol;
            }
        }
        std::cout << "|" << std::endl;
    }
}
