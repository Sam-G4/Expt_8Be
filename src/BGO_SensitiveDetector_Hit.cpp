#include "BGO_SensitiveDetector_Hit.h"
#include "G4VVisManager.hh"
#include "G4Colour.hh"
#include "G4Circle.hh"
#include "G4VisAttributes.hh"
#include "G4UnitsTable.hh"

BGO_SensitiveDetector_Hit::BGO_SensitiveDetector_Hit(): fDetectorID(-1), G4VHit(), fEdep(0.), fPos(G4ThreeVector()), fAngle(0.), fTime(0.), fTrackID(-1)  {
}

BGO_SensitiveDetector_Hit::~BGO_SensitiveDetector_Hit() {}

//Setters and Getters
void BGO_SensitiveDetector_Hit::SetDetectorID(G4int id) {
    fDetectorID = id;
}

G4int BGO_SensitiveDetector_Hit::GetDetectorID() const {
    return fDetectorID;
}

void BGO_SensitiveDetector_Hit::SetEdep(G4double edep) {
    fEdep = edep;
}

G4double BGO_SensitiveDetector_Hit::GetEdep() const {
    return fEdep;
}
void BGO_SensitiveDetector_Hit::SetPosition(const G4ThreeVector& pos) {
    fPos = pos;
}

G4ThreeVector BGO_SensitiveDetector_Hit::GetPosition() const {
    return fPos;
}

void BGO_SensitiveDetector_Hit::SetAngle(G4double angle) {
    fAngle = angle;
}

G4double BGO_SensitiveDetector_Hit::GetAngle() const {
    return fAngle;//what angle will it retrieve?
}

void BGO_SensitiveDetector_Hit::SetTime(G4double time) {
    fTime = time;
}

G4double BGO_SensitiveDetector_Hit::GetTime() const {
    return fTime;//how will it define time?
}

void BGO_SensitiveDetector_Hit::SetTrackID(G4int trackid) {
    fTrackID = trackid;
}

G4int BGO_SensitiveDetector_Hit::GetTrackID() const {
    return fTrackID;
}
/*    
void BGO_SensitiveDetector_Hit::SetParticleName(const G4String& name) {
    fParticleName = name;
}
G4String BGO_SensitiveDetector_Hit::GetParticleName() const {
    return fParticleName;
}
void BGO_SensitiveDetector_Hit::SetKineticEnergy(G4double kinE) {
    fKineticEnergy = kinE;
}

G4double BGO_SensitiveDetector_Hit::GetKineticEnergy() const {
    return fKineticEnergy;
}*/

//Visualization
void BGO_SensitiveDetector_Hit::Draw() {
G4VVisManager* visManager = G4VVisManager::GetConcreteInstance();
    if (!visManager) return;

    G4Circle circle(fPos);
    circle.SetScreenSize(4.0);
    circle.SetFillStyle(G4Circle::filled);
    G4Colour colour(0.0, 1.0, 0.0); // red
    G4VisAttributes attribs(colour);
    circle.SetVisAttributes(attribs);

    visManager->Draw(circle);
    }
    
 void BGO_SensitiveDetector_Hit::Print() {
  /*  G4cout << "Hit: "
           << "Detector ID = " << fDetectorID
           << ", Energy = " << G4BestUnit(fEdep,"Energy")
           << ", Position = " << fPos
           << G4endl;*/
           //G4cout << "Hello from print in SD_hit"<<G4endl;//Prints this line every time in any step where dep. E = non zero: as we wrote hit->Print inside our ProcessHits() fn.
           
}   
