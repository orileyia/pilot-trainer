#ifndef AIRCRAFT_H
#define AIRCRAFT_H

class Aircraft {
public:
    Aircraft();

    void update();
    void changeAoA(double delta);
    void restartEngines();

    double getAltitude() const;
    double getAirspeed() const;
    double getAoA() const;
    double getRadarAltitude() const;
    double getEnergy() const;
    double getThrust() const;
    bool isStalled() const;
    bool isCrashed() const;
    bool areEnginesOff() const;
    bool isRestartingEngines() const;

    static const double altitudeCeiling;

private:
    double altitude; // in feet
    double airspeed; // in knots
    double angleOfAttack; // in degrees
    double verticalSpeed; // in feet per minute
    double terrainAltitude; // altitude of the terrain below the aircraft
    double energy;
    double thrust;
    bool stalled;
    bool crashed;
    bool enginesOff;
    bool restartingEngines;
    double engineRestartTimer;
};

#endif // AIRCRAFT_H
