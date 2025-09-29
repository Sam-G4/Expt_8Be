#include "Expt_8Be_TrackingAction.h"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"

Expt_8Be_TrackingAction::Expt_8Be_TrackingAction()  {
}

Expt_8Be_TrackingAction::~Expt_8Be_TrackingAction() {}

void Expt_8Be_TrackingAction::PreUserTrackingAction(const G4Track *track){
std::cout <<"Tracking Action begin....." << std::endl;
}

void Expt_8Be_TrackingAction::PostUserTrackingAction(const G4Track *track){
std::cout <<"Tracking Action ends....." << std::endl;
}

