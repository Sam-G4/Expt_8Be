#ifndef EXPT_8BE_STEPPINGACTION_HH
#define EXPT_8BE_STEPPINGACTION_HH

#include "G4UserSteppingAction.hh"

class Expt_8Be_SteppingAction : public G4UserSteppingAction {
public:
    Expt_8Be_SteppingAction();
    virtual ~Expt_8Be_SteppingAction();

    virtual void UserSteppingAction(const G4Step*);
};

#endif
