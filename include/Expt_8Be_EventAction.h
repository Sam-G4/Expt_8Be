#ifndef EXPT_8BE_EVENTACTION_HH
#define EXPT_8BE_EVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"
class Expt_8Be_EventAction : public G4UserEventAction {
public:
    Expt_8Be_EventAction();
    virtual ~Expt_8Be_EventAction();
    virtual void BeginOfEventAction(const G4Event *event);
    virtual void EndOfEventAction(const G4Event *event);
};

#endif
