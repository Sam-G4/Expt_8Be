#ifndef EXPT_8BE_SENSITIVEDETECTOR_HH
#define EXPT_8BE_SENSITIVEDETECTOR_HH

#include "G4VSensitiveDetector.hh"

class Expt_8Be_SensitiveDetector : public G4VSensitiveDetector {
public:
    Expt_8Be_SensitiveDetector(const G4String& name);
    virtual ~Expt_8Be_SensitiveDetector();

    virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history);
};

#endif
