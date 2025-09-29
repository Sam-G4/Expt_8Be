#include "BGO_SensitiveDetector.h"
#include "BGO_SensitiveDetector_Hit.h"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"
#include "G4UnitsTable.hh"


#include "G4HCofThisEvent.hh"
#include "G4SDManager.hh"
#include "G4AnalysisManager.hh"
#include "Randomize.hh"




BGO_SensitiveDetector::BGO_SensitiveDetector(const G4String& name)
 : G4VSensitiveDetector(name), fHitsCollection(nullptr)
{
    collectionName.insert("BGO_HitsColl");  // Register name with SD manager
}

BGO_SensitiveDetector::~BGO_SensitiveDetector() {}


// Initialize at start of event
void BGO_SensitiveDetector::Initialize(G4HCofThisEvent* hce)
{
    fHitsCollection = new BGO_HitsCollection(SensitiveDetectorName, collectionName[0]);

    static G4int hcID = -1;
    if (hcID < 0) {
        hcID = G4SDManager::GetSDMpointer()->GetCollectionID( collectionName[0]);
    }
    hce->AddHitsCollection(hcID, fHitsCollection);
    
}

//called every time a step is made
G4bool BGO_SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    //G4cout << "[DEBUG] Entering ProcessHits!" << G4endl;
    G4double edep = step->GetTotalEnergyDeposit();
    if (edep == 0.) return false;
	
    
	
    // Create a new hit
    BGO_SensitiveDetector_Hit* hit = new BGO_SensitiveDetector_Hit();

    // Get position of step
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4ThreeVector pos = prePoint->GetPosition();
    
    //G4cout << "[DEBUG] Hit at " << pos << " with " << G4BestUnit(edep,"Energy") << G4endl;


    // Get direction and angle from momentum
    G4ThreeVector momentumDir = step->GetTrack()->GetMomentumDirection();
    G4double angle = momentumDir.angle(G4ThreeVector(0, 1, 0)); // angle w.r.t y-axis

    // Fill hit info using setters
    hit->SetEdep(edep);
    hit->SetPosition(pos);
    hit->SetAngle(angle);//.................check??
    hit->SetTime(prePoint->GetGlobalTime());
    hit->SetTrackID(step->GetTrack()->GetTrackID());
    hit->SetDetectorID(prePoint->GetTouchableHandle()->GetCopyNumber());
    //hit->Print();
    

    // Add to collection
    fHitsCollection->insert(hit);

    return true;
}

//called at end of event
void BGO_SensitiveDetector::EndOfEvent(G4HCofThisEvent*) 
{

G4int nHits = fHitsCollection->entries();
   // std::cout << "===EndOfEvent From BGO SD====================================" << std::endl; 
 //   std::cout << "No. of Hits : " << nHits << std::endl;

   //to fill histogram without using EventAction
    //G4double totalEdep = 0.0;
    G4double edepByDetector[21] = {0.};
    G4double totalEdep = 0.0;
    G4int nDetectorsHit = 0; //count how many detectors store energy per event
    auto analysisManager = G4AnalysisManager::Instance();

    for (G4int i = 0; i < nHits; ++i) {

        BGO_SensitiveDetector_Hit* hit = (*fHitsCollection)[i];

         
        G4double edep = hit->GetEdep();
        G4ThreeVector pos = hit->GetPosition();
        G4double angle = hit->GetAngle();
        G4int id = hit->GetDetectorID();
        //G4cout << "id_detector"<<id_detector<<G4endl;
        
        if (edep > 0.){
        
        totalEdep += edep;
        
         if ((id >= 0 && id <= 6) || (id >= 10 && id <= 16)) {
        edepByDetector[id] += edep;}

        nDetectorsHit++;
   }
        
       G4double x_pos = pos.x();
        G4double z_pos = pos.z();
        G4double y_pos = pos.y();
        
        if (y_pos > 0) {
        // Hits in detector array at +y
        analysisManager->FillH2(0, z_pos, x_pos);  // histogram ID 0
    } else {
        // Hits in detector array at -y
        analysisManager->FillH2(1, z_pos, x_pos); 
           }
   }

   // std::cout << "Total Energy Deposited: " << G4BestUnit(totalEdep, "Energy") << std::endl;
              
        for (G4int id = 0; id < 17; ++id) {
    if (id >= 0 && id <= 6) { // Up BGOs (0-6)
	if (edepByDetector[id] > 0.) {
            G4double resolution = 0.10;
            G4double sigma = resolution * edepByDetector[id] / 2.35;
            G4double smearedEdep = G4RandGauss::shoot(edepByDetector[id], sigma);
            analysisManager->FillH1(id, smearedEdep); // Columns 0-6
            analysisManager->FillH1(15, id);
        }
    }
    else if (id >= 10 && id <= 16) { // Down BGOs (10-16)
        if (edepByDetector[id] > 0.) {
            G4double resolution = 0.10;
            G4double sigma = resolution * edepByDetector[id] / 2.35;
            G4double smearedEdep = G4RandGauss::shoot(edepByDetector[id], sigma);
            analysisManager->FillH1(id-3, smearedEdep); // Columns 7-13
            analysisManager->FillH1(16, id);
        }
    }
}
	
	
	if (totalEdep > 0.){
      
	G4double resolution = 0.10;  // 10% resolution (adjust as needed)
	G4double sigma = resolution * totalEdep/ 2.35;
	G4double smearedEdep = G4RandGauss::shoot(totalEdep, sigma);
	analysisManager->FillH1(14, smearedEdep);
	analysisManager->FillNtupleDColumn(2, smearedEdep);
	}
     
	if (nDetectorsHit == 1 && totalEdep > 0.) {
    G4double smearedEdep = G4RandGauss::shoot(totalEdep, 0.10 * totalEdep / 2.35);
    analysisManager->FillH1(17, smearedEdep);  // Backscatter peak will appear here
}
//analysisManager->FillNtupleDColumn(2, smearedEdep);
analysisManager->FillNtupleDColumn(3, totalEdep );
analysisManager->AddNtupleRow();
  
 }
 
