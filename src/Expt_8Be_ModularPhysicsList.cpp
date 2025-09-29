#include "Expt_8Be_ModularPhysicsList.h"
#include "G4EmStandardPhysics.hh" 
#include "G4DecayPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4HadronElasticPhysics.hh"
#include "G4HadronPhysicsQGSP_BIC.hh"
#include "G4IonPhysics.hh"
#include "G4StoppingPhysics.hh"


Expt_8Be_ModularPhysicsList::Expt_8Be_ModularPhysicsList()  {
    //TODO : Add the desired physics constuctors
    SetVerboseLevel(1);

	G4cout << "Constructing ModularPhysicsList.........................................................................." << G4endl;

   RegisterPhysics(new G4EmStandardPhysics());
 //G4cout << "Registered G4EmStandardPhysics.........................................................................." << G4endl;


    // Decays
   
    RegisterPhysics(new G4RadioactiveDecayPhysics());
    // G4cout << "Registered G4RadioactiveDecayPhysics...................................................................." << G4endl;
    RegisterPhysics(new G4DecayPhysics());
    //G4cout << "Registered G4DecayPhysics................................................................................" << G4endl;
    // Hadronic physics
    RegisterPhysics(new G4HadronElasticPhysics());
    G4cout << "Registered G4HadronElasticPhysics" << G4endl;

    RegisterPhysics(new G4HadronPhysicsQGSP_BIC());
    G4cout << "Registered G4HadronPhysicsQGSP_BIC" << G4endl;

    RegisterPhysics(new G4IonPhysics());
    G4cout << "Registered G4IonPhysics" << G4endl;

    RegisterPhysics(new G4StoppingPhysics());
    G4cout << "Registered G4StoppingPhysics" << G4endl;
    
}

Expt_8Be_ModularPhysicsList::~Expt_8Be_ModularPhysicsList() {}


