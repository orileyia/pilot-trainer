#include "aircraft.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>


const double Aircraft::altitudeCeiling = 50000.0;

Aircraft::Aircraft() : altitude(10000), airspeed(250), angleOfAttack(4.0), verticalSpeed(0), terrainAltitude(5000), energy(100.0), thrust(75.0), stalled(false), crashed(false), enginesOff(false), restartingEngines(false), engineRestartTimer(0.0) {}

void Aircraft::update() {
    // if crashed already check
    if (crashed) {
        verticalSpeed = 0;
        airspeed = 0;
        return; 
    }

    //crash plane
    if (getRadarAltitude() <= 0) {
        crashed = true;
        altitude = terrainAltitude;
        verticalSpeed = 0;
        return;
    }

    // ceiling
    //overshoot - how much over ceiling is plane
    if (!restartingEngines) {
        if (altitude > altitudeCeiling) {
            double overshootFactor = (altitude - altitudeCeiling) / (altitudeCeiling * 0.5);
            thrust = 75.0 * (1.0 - std::min(1.0, overshootFactor));
        } else {
            thrust = 75.0; //normalise below ceiling
        }

        if (thrust <= 0) {
            thrust = 0;
            enginesOff = true;
        }
    }


    //phys model

    // energy calcs
    double optimalAoA = 2.0;
    double drag = std::abs(angleOfAttack - optimalAoA) * 0.1;
    energy -= drag;

    //gain energy from thrust
    if (!enginesOff) {
        energy += thrust / 100.0;
    } else {
        energy -= 0.2; //energy loss when engines off
    }

    //diving energy gain (gravity!!!)
    if (angleOfAttack < 0) {
        energy += -angleOfAttack * 0.1;
    }
    if (energy > 150.0) energy = 150.0;
    //stall plane
    if (energy < 0) {
        energy = 0;
        stalled = true;
    }

    //AoA, VS, Airspeed
    if (!stalled) {
        const double PI = 3.1415926535;
        const double criticalAoA = 15.0;
        double liftCoefficient;

        if (angleOfAttack > criticalAoA * 1.2) {
            liftCoefficient = 0.2;
        } else if (angleOfAttack > criticalAoA) {
            liftCoefficient = 1.0 - (angleOfAttack - criticalAoA) / (criticalAoA * 0.2);
            //decrease lift past stall AoA
        } else if (angleOfAttack < 0) {
            liftCoefficient = angleOfAttack * 0.05;
        }
        else {
            //lift coefficient increase with AoA up to critical AoA
            //sine curve for lift model
            liftCoefficient = sin((angleOfAttack / criticalAoA) * (PI / 2.0));
        }

        if (liftCoefficient < -0.5) liftCoefficient = -0.5;

        //lift is airspeed^2 * lift coefficient
        double lift = airspeed * airspeed * liftCoefficient;

        //for 250 kts aispeed and 2 AoA
        const double aircraftWeightFactor = 12500.0; 

        //VS
        verticalSpeed = (lift - aircraftWeightFactor) / 15.0;

    } else {
        // Stall behavior
        verticalSpeed = -5000; //rapid descent
        angleOfAttack = 20;    //high AoA during stall
        if (energy > 20) {
            stalled = false; //recover from stall
        }
    }

    //altitude

    //update loop 100ms. Vertical speed is in ft/min.
    //altitude change per tick = verticalSpeed * (100ms / 60000ms)
    altitude += verticalSpeed / 600.0;
    airspeed = 150 + (energy * 1.5);

    //terrain altitude changes
    terrainAltitude += (rand() % 11 - 5);
    if (terrainAltitude < 0) {
        terrainAltitude = 0;
    }

    // Engine Restart Timer
    if (restartingEngines) {
        engineRestartTimer -= 1;
        if (engineRestartTimer <= 0) {
            restartingEngines = false;
            enginesOff = false;
            thrust = 75.0; // Restore thrust
        }
    }
}

void Aircraft::restartEngines() {
    if (enginesOff && !restartingEngines) {
        restartingEngines = true;
        engineRestartTimer = 150; // 15 sec
    }
}

void Aircraft::changeAoA(double delta) {
    if (!crashed) {
        angleOfAttack += delta;
    }
}

double Aircraft::getAltitude() const {
    return altitude;
}

double Aircraft::getAirspeed() const {
    return airspeed;
}

double Aircraft::getAoA() const {
    return angleOfAttack;
}

double Aircraft::getRadarAltitude() const {
    return altitude - terrainAltitude;
}

double Aircraft::getEnergy() const {
    return energy;
}

double Aircraft::getThrust() const {
    return thrust;
}

bool Aircraft::isStalled() const {
    return stalled;
}

bool Aircraft::isCrashed() const {
    return crashed;
}

bool Aircraft::areEnginesOff() const {
    return enginesOff;
}

bool Aircraft::isRestartingEngines() const {
    return restartingEngines;
}
