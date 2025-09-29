#include "Expt_8Be_PrimaryGeneratorAction.h"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "globals.hh"
#include "G4RandomTools.hh"
Expt_8Be_PrimaryGeneratorAction::Expt_8Be_PrimaryGeneratorAction() {
 G4int n_particle = 1;
    fParticleGun = new G4ParticleGun(n_particle);

    // Proton beam
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    auto particle = particleTable->FindParticle("proton");
    fParticleGun->SetParticleDefinition(particle);

    fParticleGun -> SetParticlePosition(G4ThreeVector(0.,0., -5*cm));
    fParticleGun -> SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
    fParticleGun->SetParticleEnergy(20.*MeV);    
}

Expt_8Be_PrimaryGeneratorAction::~Expt_8Be_PrimaryGeneratorAction() {
    delete fParticleGun;
}
// --- In GeneratePrimaries (replace your previous version) ---
void Expt_8Be_PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
   
        fParticleGun->GeneratePrimaryVertex(anEvent);
    
}


