#ifndef INSTRUMENTS_H
#define INSTRUMENTS_H

#include "aircraft.h"
#include <iostream>

class Instrument {
public:
    virtual void display() const = 0;
    virtual ~Instrument() {}
};

class Altimeter : public Instrument {
public:
    Altimeter(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class RadarAltimeter : public Instrument {
public:
    RadarAltimeter(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class AirspeedIndicator : public Instrument {
public:
    AirspeedIndicator(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class AoAIndicator : public Instrument {
public:
    AoAIndicator(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class EnergyInstrument : public Instrument {
public:
    EnergyInstrument(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class ThrustInstrument : public Instrument {
public:
    ThrustInstrument(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class WarningSystem : public Instrument {
public:
    WarningSystem(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

class ArtificialHorizon : public Instrument {
public:
    ArtificialHorizon(const Aircraft& aircraft);
    void display() const override;

private:
    const Aircraft& aircraft;
};

#endif // INSTRUMENTS_H
