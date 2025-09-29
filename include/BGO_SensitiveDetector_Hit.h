#ifndef BGO_SENSITIVEDETECTOR_HIT_HH
#define BGO_SENSITIVEDETECTOR_HIT_HH

#include "G4VHit.hh"
#include "G4THitsCollection.hh"
#include "G4ThreeVector.hh"

class BGO_SensitiveDetector_Hit : public G4VHit {
private:
	G4int fDetectorID;
	G4double fEdep;
	G4ThreeVector fPos;
	G4double fAngle;
	G4double fTime;
	G4int fTrackID;
	//G4String fParticleName;   // name of particle creating the hit (e.g. "gamma", "alpha")
	//G4double fKineticEnergy;  // kinetic energy of particle at hit
public:
    BGO_SensitiveDetector_Hit();
    virtual ~BGO_SensitiveDetector_Hit();
    
     // Setters and getters
    void SetDetectorID(G4int id);
    G4int GetDetectorID() const;

    void SetPosition(const G4ThreeVector& pos);
    G4ThreeVector GetPosition() const;

    void SetEdep(G4double edep);
    G4double GetEdep() const;
    
    void SetAngle(const G4double angle);
    G4double GetAngle() const;
    
    void SetTime(const G4double time);
    G4double GetTime() const;
    
    void SetTrackID(const G4int trackid);
    G4int GetTrackID() const;

    // Override virtual methods for hit visualization and printing
    void Draw() override;
    void Print() override;
    
};

typedef G4THitsCollection<BGO_SensitiveDetector_Hit> BGO_HitsCollection;

#endif
