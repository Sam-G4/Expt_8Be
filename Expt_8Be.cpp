#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "QGSP_BERT.hh"
#include "QGSP_BIC_HP.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "Expt_8Be_DetectorConstruction.h"
#include "Expt_8Be_PrimaryGeneratorAction.h"
#include "Expt_8Be_SteppingAction.h"
#include "Expt_8Be_ModularPhysicsList.h"
#include "Expt_8Be_RunAction.h"
#include "Expt_8Be_EventAction.h"

#include "QGSP_BIC_AllHP.hh"
#include "FTFP_BERT.hh"
#include "Shielding.hh"

int main(int argc, char** argv) {
    G4UIExecutive* ui = nullptr;
    if (argc == 1) {
        ui = new G4UIExecutive(argc, argv);
    }

    G4RunManager* runManager = new G4RunManager;
    runManager->SetUserInitialization(new Expt_8Be_DetectorConstruction());
  //runManager->SetUserInitialization(new QGSP_BIC_HP);
  //runManager->SetUserInitialization(new Expt_8Be_ModularPhysicsList());
  G4VModularPhysicsList* physicsList = new QGSP_BIC_HP();
runManager->SetUserInitialization(physicsList);
  runManager->SetUserAction(new Expt_8Be_PrimaryGeneratorAction());
  runManager->SetUserAction(new Expt_8Be_RunAction());
  runManager->SetUserAction(new Expt_8Be_SteppingAction());
    
  runManager->Initialize();

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* UImanager = G4UImanager::GetUIpointer();
    if ( ! ui ) {
    // batch mode
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command+fileName);
  }
  else {
    // interactive mode
    UImanager->ApplyCommand("/control/execute vis.mac");
    ui->SessionStart();
    delete ui;
  }

    delete visManager;
    delete runManager;

    return 0;
}
