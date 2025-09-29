#include "SiCD_SensitiveDetector.h"
#include "SiCD_SensitiveDetector_Hit.h"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"
#include "G4SDManager.hh"
//#include "G4Alpha.hh"

//#include "G4UserEventAction.hh"
//#include "SiCD_EventAction.h"
//#include "G4RunManager.hh"
#include "G4HCofThisEvent.hh"


// Initialize static collection ID
G4int SiCD_SensitiveDetector::fCollectionID = -1;

SiCD_SensitiveDetector::SiCD_SensitiveDetector(const G4String& name) : G4VSensitiveDetector(name), fHitsCollection(nullptr)
{
	collectionName.insert("SiCD_HitsColl");	
}

SiCD_SensitiveDetector::~SiCD_SensitiveDetector() {}

//called at begining of each event
void SiCD_SensitiveDetector::Initialize(G4HCofThisEvent* hce)
{
    fHitsCollection = new G4THitsCollection<SiCD_SensitiveDetector_Hit>(
        SensitiveDetectorName, collectionName[0]);

    if (fCollectionID < 0) {
        // Correct way: use full collection name
        fCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID(SensitiveDetectorName + "/" + collectionName[0]);
    }

    hce->AddHitsCollection(fCollectionID, fHitsCollection);
}

//called every time a step is made
G4bool SiCD_SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    G4double edep = step->GetTotalEnergyDeposit();
    if (edep == 0) return false;

    auto hit = new SiCD_SensitiveDetector_Hit();
    hit->SetEnergy(edep);

    G4int detID = step->GetPreStepPoint()->GetTouchableHandle()->GetCopyNumber();
    hit->SetDetectorID(detID);

    G4ThreeVector pos = step->GetPreStepPoint()->GetPosition();
    hit->SetPosition(pos);
    
    //to get particle name
    G4Track* track = step->GetTrack();
    G4String particleName = track->GetDefinition()->GetParticleName();
    hit->SetParticleName(particleName);
  
    //hit->Print( ); //prints hits in one event(here usually 4) for all events
  
    fHitsCollection->insert(hit);
    return true;
}


//called at end of event
void SiCD_SensitiveDetector::EndOfEvent(G4HCofThisEvent*) {

//std::cout << " ==============Hello from endofevent SD=========================" << std::endl; 
  G4int nHits= fHitsCollection->entries();
 //std::cout <<"No. of Hits : "<< nHits <<std::endl;
 
 //to fill histogram without using EventAction
 	double dE = 0, E = 0;
 	for (unsigned int i = 0; i < nHits; i++) {
 	//(*fHitsCollection)[i]->Print();   //prints the SD_Hit Print() output
 	//(*fHitsCollection)[i]->Draw(); 
 	
 	G4ThreeVector position = (*fHitsCollection)[i]-> GetPosition();
 	G4double x_pos = position.x();
        G4double y_pos = position.y();	
        
 	
 	auto analMan = G4AnalysisManager::Instance();
 	analMan->FillH2(3, x_pos, y_pos);
 	
 	//Distribution in Strips
 	G4int id = (*fHitsCollection)[i]->GetDetectorID();
 	if (id>=0 && id <=63){
 	analMan->FillH1(18, id);}
 	
 	else if(id >= 100 && id <= 163){ 
 	analMan->FillH1(19,id);
 	}
 	
 //For Sector distribution
 	if (id>=64 && id <=79){
 	analMan->FillH1(20, id);}
 	
 	else if(id >= 164 && id <= 179){ 
 	analMan->FillH1(21,id);
 	}
 	
 	
 	if ((*fHitsCollection)[i]->GetDetectorID() < 100) {
	dE += (*fHitsCollection)[i]->GetEnergy();
    } else {
	E += (*fHitsCollection)[i]->GetEnergy();
    }
  }
 	
//std::cout << "dE: " <<dE<< " & E: "<<E <<std::endl;
G4AnalysisManager *analMan = G4AnalysisManager::Instance();analMan->FillH2(2,E, dE);
analMan->FillNtupleDColumn(0, E);
analMan->FillNtupleDColumn(1, dE );
analMan->AddNtupleRow();
}


 
