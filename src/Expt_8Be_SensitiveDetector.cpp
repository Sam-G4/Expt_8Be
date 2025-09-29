#include "Expt_8Be_SensitiveDetector.h"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"

Expt_8Be_SensitiveDetector::Expt_8Be_SensitiveDetector(const G4String& name) : G4VSensitiveDetector(name) {}

Expt_8Be_SensitiveDetector::~Expt_8Be_SensitiveDetector() {}

G4bool Expt_8Be_SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*) {
    G4Track* track = step->GetTrack();
    G4double energy = track->GetKineticEnergy();
    G4cout << "Detected energy: " << energy / MeV << " MeV" << G4endl;
    
    //TODO :  Add Whatall information you want to get from steps
    return true;
}
