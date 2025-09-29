#ifndef EXPT_8BE_DETECTORCONSTRUCTION_HH
#define EXPT_8BE_DETECTORCONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4Material.hh"
#include "G4LogicalVolume.hh"
#include "G4Colour.hh"
#include "globals.hh"

class Expt_8Be_DetectorConstruction : public G4VUserDetectorConstruction {
public:
    Expt_8Be_DetectorConstruction();
    virtual ~Expt_8Be_DetectorConstruction();

    virtual G4VPhysicalVolume* Construct();
    
    //BGO
    void  BuildBGODetector(G4Material* BGO_Material, G4LogicalVolume* mothervol, G4double yPos, G4int copyOffset, G4String baseName,G4Colour colour, G4VSensitiveDetector* detector);
       
    //SiCD
    void BuildSiCDDetector(G4Material* material, G4LogicalVolume* logicWorld,
                           G4double zPos_front,G4double zPos_back, G4double thickness,
                           G4int copyOffset, G4Colour colour,G4Colour colour2,
                           G4String baseName, G4VSensitiveDetector* detector);

};

#endif
