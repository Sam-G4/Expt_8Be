#ifndef EXPT_8BE_TRACKINGACTION_HH
#define EXPT_8BE_TRACKINGACTION_HH

#include "G4UserTrackingAction.hh"
#include "G4Track.hh"

class Expt_8Be_TrackingAction : public G4UserTrackingAction {
public:
    Expt_8Be_TrackingAction();
    virtual ~Expt_8Be_TrackingAction();
    virtual void PreUserTrackingAction(const G4Track *track);
    virtual void PostUserTrackingAction(const G4Track *track);
};

#endif
