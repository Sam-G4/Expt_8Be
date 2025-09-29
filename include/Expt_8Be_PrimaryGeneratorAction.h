#ifndef EXPT_8BE_PRIMARYGENERATORACTION_HH
#define EXPT_8BE_PRIMARYGENERATORACTION_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"

class Expt_8Be_PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
public:
    Expt_8Be_PrimaryGeneratorAction();
    virtual ~Expt_8Be_PrimaryGeneratorAction();

    virtual void GeneratePrimaries(G4Event* anEvent);
public:
    G4ParticleGun *fParticleGun;
    G4double getSigma_cm2(G4double E_MeV);
};

#endif
