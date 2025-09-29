#ifndef EXPT_8BE_RUNACTION_HH
#define EXPT_8BE_RUNACTION_HH

class G4Run;

#include "G4UserRunAction.hh"
#include "G4Event.hh"
class Expt_8Be_RunAction : public G4UserRunAction {
public:
    Expt_8Be_RunAction();
    virtual ~Expt_8Be_RunAction();
    virtual void BeginOfRunAction(const G4Run*);
    virtual void EndOfRunAction(const G4Run*);
};

#endif
