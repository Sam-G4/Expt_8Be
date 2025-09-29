#ifndef EXPT_8BE_USERPHYSICSLIST_HH
#define EXPT_8BE_USERPHYSICSLIST_HH

#include "G4VUserPhysicsList.hh"

class Expt_8Be_UserPhysicsList : public G4VUserPhysicsList {
public:
    Expt_8Be_UserPhysicsList();
    virtual ~Expt_8Be_UserPhysicsList();
    virtual void ConstructParticle(); 
    virtual void ConstructProcess(); 
};

#endif
