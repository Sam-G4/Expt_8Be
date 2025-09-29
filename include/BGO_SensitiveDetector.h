#ifndef BGO_SENSITIVEDETECTOR_HH
#define BGO_SENSITIVEDETECTOR_HH

#include "G4VSensitiveDetector.hh"
#include "BGO_SensitiveDetector_Hit.h"
#include "globals.hh"

class G4Step;
class G4TouchableHistory;

class BGO_SensitiveDetector : public G4VSensitiveDetector {
public:
    BGO_SensitiveDetector(const G4String& name);
    virtual ~BGO_SensitiveDetector();
     

    virtual void Initialize(G4HCofThisEvent* hce) override;
    virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
    virtual void EndOfEvent(G4HCofThisEvent* hce) override;    
    
private:
    BGO_HitsCollection* fHitsCollection;
    //G4double fEventEdep;
        
};

#endif
