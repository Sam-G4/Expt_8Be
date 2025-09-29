#include "Expt_8Be_RunAction.h"
#include "G4Run.hh"
#include "G4AnalysisManager.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

Expt_8Be_RunAction::Expt_8Be_RunAction()  {}

Expt_8Be_RunAction::~Expt_8Be_RunAction() {}

void Expt_8Be_RunAction::BeginOfRunAction(const G4Run*){
G4cout<<"Run started//////////////////" << G4endl;
	G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();
  	analysisManager->OpenFile("output_Merge_QGSP.root");
  	G4cout << "Opened output_Merge.root for writing analysis data." << G4endl;
  	
  	for(G4int i =0; i<7; i++){
  	analysisManager->CreateH1("Edep_Up"+std::to_string(i+1) ,"EDep__Up_BGO"+std::to_string(i+1) , 1000, 0, 100*keV);
  	}
  	
  	for(G4int i =7; i<14; i++){
  	analysisManager->CreateH1("Edep_Down"+std::to_string(i+1) ,"EDep__Down_BGO"+std::to_string(i+1) , 1000, 0, 100*keV);
  	}
  	
  	analysisManager->CreateH2("Hit_Up", "Hit Map for Up BGOs", 50, -200., 200, 50, -200., 200.);
  	analysisManager->CreateH2("Hit_Down", "Hit Map for Down BGOs", 50, -200., 200, 50, -200., 200.);
  	analysisManager->CreateH1("Edep_cumulative", "Total energy deposited in all 14 BGO", 1000, 0., 100 *keV);
  	analysisManager->CreateH1("BGO-HitCount_Up","Counts distribution in Up BGOs", 9, 0, 9);
  	analysisManager->CreateH1("BGO-HitCount_Down","Counts distribution in Down BGOs", 9, 9, 18);
  	analysisManager->CreateH1("Edep_with_Backscatt", "Total energy deposited if single det. is fired ", 1000, 0., 100 *keV);
  	
  	//Si-CD detector
  	analysisManager->CreateH2("dE-E", "dE v/s E", 1000, 0, 20, 1000, 0, 20);
  	analysisManager->CreateH2("X - Y", "X v/s Y Plot", 50, -60, 60, 50, -60, 60); 
  	analysisManager->CreateH1("Strip_counts_dE", "Distribution in strips of dE", 500, 0, 80);
analysisManager->CreateH1("Strip_counts_E", "Distribution in strips of E", 500, 100, 180);
analysisManager->CreateH1("Sector_counts_dE", "Distribution of particles in sector for dE", 500, 64, 80);
analysisManager->CreateH1("Sector_counts_E", "Distribution of particles in sector for E", 500, 164, 180);

  	
  	analysisManager->CreateNtuple("ftree", "Simple tree for Si-CD & BGO Data");
  analysisManager->CreateNtupleDColumn("eDep_E");
  analysisManager->CreateNtupleDColumn("eDep_dE");
  analysisManager->CreateNtupleDColumn("smearedEdep");
  analysisManager->CreateNtupleDColumn("totalEdep");
  analysisManager->CreateNtupleDColumn("bgo-mult");
  for (int i=0; i<14; ++i) {
  analysisManager->CreateNtupleDColumn("bgo_E_"+std::to_string(i));   // E in crystal i
  analysisManager->CreateNtupleDColumn("bgo_time_"+std::to_string(i));
}
  analysisManager->FinishNtuple();
}

void Expt_8Be_RunAction::EndOfRunAction(const G4Run*){
	G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();
  	analysisManager->Write();
	analysisManager->CloseFile();
	G4cout << "Analysis data written and file closed." << G4endl;

}

