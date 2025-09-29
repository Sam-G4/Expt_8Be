#include "Expt_8Be_DetectorConstruction.h"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
//#include "Expt_8Be_SensitiveDetector.h"
#include "BGO_SensitiveDetector.h"
#include "SiCD_SensitiveDetector.h"
#include "G4SDManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Polyhedra.hh"
#include "G4Tubs.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4SubtractionSolid.hh"

Expt_8Be_DetectorConstruction::Expt_8Be_DetectorConstruction() {}

Expt_8Be_DetectorConstruction::~Expt_8Be_DetectorConstruction() {}

//Making BGO ------------------------------------------------------
void  Expt_8Be_DetectorConstruction::BuildBGODetector(G4Material* BGO_Material, G4LogicalVolume* mothervol, G4double yPos, G4int copyOffset, G4String baseName,G4Colour colour, G4VSensitiveDetector* detector){
	 
	G4double innerRadius = 0.0;       // solid, not hollow
	G4double outerRadius = 7.6 / (2 * std::cos(CLHEP::pi / 6.0)) * cm; // for face-to-face = 7.6 cm
	G4double halfHeight = 7.6 / 2.0 * cm;// half-height along Z
	
	G4double zPlane[2]   = { -halfHeight, +halfHeight };
	G4double rInner[2]   = { 0.0, 0.0 };
	G4double rOuter[2]   = { outerRadius, outerRadius };
	
	G4Polyhedra* solidBGO = new G4Polyhedra(baseName + "_BGO", 0.0,360.0 * deg, 6, 2, zPlane, rInner, rOuter); 

	G4LogicalVolume* logicBGO = new G4LogicalVolume(solidBGO, BGO_Material, "LogicBGO");

	logicBGO -> SetSensitiveDetector(detector);
          
	G4VisAttributes* vis = new G4VisAttributes(colour);
    	vis->SetVisibility(true);
        //vis->SetForceSolid(true); // Optional
    	logicBGO->SetVisAttributes(vis);

//Placing the BGOs
	G4double spacing = outerRadius * 2;  // 7.6 cm
	G4RotationMatrix* rotX = new G4RotationMatrix();
	rotX->rotateX(-90.0 * deg); // Z → Y
	// Define positions: center + 6 hexagon points around
	std::vector<G4ThreeVector> positions;
	positions.push_back(G4ThreeVector(0, yPos, 0)); //Centre crystal position
	for (int i = 0; i < 6; ++i) {
	    double angle = i * 60.0 * CLHEP::deg;
	    double z = spacing * std::cos(angle);
	    double x = spacing * std::sin(angle);
	    positions.push_back(G4ThreeVector(x, yPos, z));
	   
	}
	for (size_t i = 0; i < positions.size(); ++i) {
	    new G4PVPlacement(rotX, positions[i],logicBGO,"PhysBGO"+baseName,mothervol,false,copyOffset + i,true);
	}
}
//Making SiCD----------------------------------------------

//Front Annular StripDetector (16 annular strips per quad)
void  Expt_8Be_DetectorConstruction::BuildSiCDDetector(G4Material* material, G4LogicalVolume* mothervol, G4double zPos_front,G4double zPos_back, G4double thickness,G4int copyOffset, G4Colour colour,G4Color colour2, G4String baseName, G4VSensitiveDetector* detector){

	for (int q = 0; q < 4; ++q) {
        G4double phiStart = q * 0.5 * CLHEP::pi;
	
	G4RotationMatrix* rotZ = new G4RotationMatrix();
            rotZ->rotateZ(phiStart);

		for (int i = 0; i < 16; ++i) {
		std::string stripName="PhysicalSiCD-dE_"+std::to_string(q)+"_";
		stripName += std::to_string(i);
    		
        	double rad_in = 2.4 + 0.15 * i;          // cm
        	double rad_out = 2.4 + 0.15 * (i + 1);   // cm
        	G4double height = thickness / 2;
            
            	G4Tubs* solid = new G4Tubs(baseName + "_Front", rad_in * cm, rad_out * cm, height, 0., 0.5 * M_PI);
                G4LogicalVolume* logic_Si = new G4LogicalVolume(solid, material, "Logic_" + baseName + "_Front_");

		logic_Si->SetSensitiveDetector(detector);

		new G4PVPlacement(rotZ,
                              G4ThreeVector(0, 0, zPos_front),
                              logic_Si,
                              stripName + "_Front",
                              mothervol,
                              false,
                              copyOffset + q * 16 + i,
                              true);

            	G4VisAttributes* vis = new G4VisAttributes(colour);
            	vis->SetVisibility(true);
            	vis->SetForceSolid(true);
            	logic_Si->SetVisAttributes(vis);
        }
    }

//Back Sector detector (16 wedges)
	for (int p = 0; p < 16; ++p) {
        G4double phiStart = (p * 22.5)*deg;

	std::string BstripName="PhysicalSiCD-E_"+std::to_string(p);
	
	G4RotationMatrix* rotZ = new G4RotationMatrix();
            rotZ->rotateZ(phiStart);
	
	 double rad_in = 2.4;  // cm
         double rad_out = 4.8; // cm
         double height = thickness / 2;
         double theta_min = 0;
         double theta_span = 22.5; //deg

	G4Tubs* solid = new G4Tubs(baseName + "_Back", rad_in *cm, rad_out *cm, height, theta_min *deg, theta_span *deg);
        G4LogicalVolume* logic_Si = new G4LogicalVolume(solid, material, "Logic_"+ baseName +"_Back");                              
  
        logic_Si->SetSensitiveDetector(detector);                               
                                       
         new G4PVPlacement(rotZ,
                              G4ThreeVector(0, 0, zPos_back),  // slightly behind front
                              logic_Si,
                              BstripName+ "_Back",
                              mothervol,
                              false,
                              copyOffset + p +64,  
                              true);

            G4VisAttributes* vis = new G4VisAttributes(colour2);
            vis->SetVisibility(true);
            vis->SetForceSolid(true);
            logic_Si->SetVisAttributes(vis);
        
    }
}                              
                                                            
                                                                                            
G4VPhysicalVolume* Expt_8Be_DetectorConstruction::Construct() {
    G4NistManager* nist = G4NistManager::Instance();
    G4Material* worldMat = nist->FindOrBuildMaterial("G4_Galactic");
    G4Material *Si = nist->FindOrBuildMaterial("G4_Si");
    // Define BGO: Bi4Ge3O12
	G4double density = 7.13 * g/cm3;
	G4int ncomponents;
	G4Material* BGO = new G4Material("BGO", density, ncomponents=3);

	G4Element* elBi = nist->FindOrBuildElement("Bi");
	G4Element* elGe = nist->FindOrBuildElement("Ge");
	G4Element* elO  = nist->FindOrBuildElement("O");

	BGO->AddElement(elBi, 4);
	BGO->AddElement(elGe, 3);
	BGO->AddElement(elO, 12);
	
    G4Material* BGO_Material = BGO;
    
    //World Volume
    G4Box* solidWorld = new G4Box("World", 0.35*m, 0.35*m, 0.35*m);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "World");
    G4VPhysicalVolume* physWorld = new G4PVPlacement(nullptr, G4ThreeVector(), logicWorld, "World", nullptr, false, 0);
    
    // --- Define 11B target material ---
//G4Isotope* B11 = new G4Isotope("B11", 5, 11, 11.009*g/mole);
//G4Element* elB11 = new G4Element("Boron11", "B11", 1);
//elB11->AddIsotope(B11, 100.*perCent);

//------- Areal density = 3.0 mg/cm2 → thickness in length units--
//---- ρ (solid B) ~ 2.34 g/cm3---------
G4double arealDensity = 3.0 * mg/cm2;
G4double densityB = 2.34 * g/cm3;
G4double thicknessB = arealDensity / densityB;  // cm


//G4Material* B11Mat = new G4Material("B11_Material", densityB, 1);
//B11Mat->AddElement(elB11, 1);
G4Material* BMat = nist->FindOrBuildMaterial("G4_B");
// --- Target solid: square foil, side = 2 cm ---
G4double foilSide = 2.0*cm;
G4Box* solidTarget = new G4Box("Target",
                               foilSide/2, foilSide/2, thicknessB/2);

G4LogicalVolume* logicTarget = new G4LogicalVolume(solidTarget, BMat, "LogicTarget");

new G4PVPlacement(nullptr,
                  G4ThreeVector(0,0,0),   // put target at origin
                  logicTarget,
                  "PhysTarget",
                  logicWorld,
                  false, 0, true);

G4VisAttributes* visT = new G4VisAttributes(G4Colour::Green());
visT->SetForceSolid(true);
logicTarget->SetVisAttributes(visT);
//----------------------------------------------------------------------------------------------------------------------
// --- Define chamber material (Steel approx = Iron) ---
/*
G4Material* steel = nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");

// Outer chamber dimensions
G4double chamberOuterR = 15*cm;  // 17 cm diameter
G4double chamberThick  = 1.0*cm;
G4double chamberHalfZ  = 6.5*cm;  // assume 20 cm long cylinder (adjust as needed)

// Inner cavity radius (leave 2 cm thick wall)
G4double chamberInnerR = chamberOuterR - chamberThick;

// Base cylinder (outer shell)
G4Tubs* solidOuter = new G4Tubs("ChamberOuter", 0, chamberOuterR, chamberHalfZ, 0, 360*deg);

// Inner cavity (air/vacuum region)
G4Tubs* solidInner = new G4Tubs("ChamberInner", 0, chamberInnerR, chamberHalfZ, 0, 360*deg);

// Beam entrance hole (small cylinder along z-axis)
//G4double holeR = 1.5*cm; // 1 cm diameter
//G4double holeHalfZ = chamberThick;  // extend through wall
//G4Tubs* solidHole = new G4Tubs("BeamHole", 0, holeR, holeHalfZ, 0, 360*deg);

// Subtraction: outer - inner
G4SubtractionSolid* solidChamber = new G4SubtractionSolid("Chamber",
                                                          solidOuter, solidInner);

// Subtract beam hole from front face
//G4ThreeVector holePos(0,0,chamberHalfZ - holeHalfZ);
//solidChamber = new G4SubtractionSolid("ChamberWithHole", solidChamber, solidHole, nullptr, holePos);

// Logical volume
G4LogicalVolume* logicChamber = new G4LogicalVolume(solidChamber, steel, "LogicChamber");

// --- Rotation: align chamber axis (z) → y
G4RotationMatrix* rotX = new G4RotationMatrix();
rotX->rotateX(90.*deg);

// Place the chamber with rotation
new G4PVPlacement(rotX,
                  G4ThreeVector(),   // keep centered
                  logicChamber,
                  "PhysChamber",
                  logicWorld,
                  false, 0, true);


G4VisAttributes* visC = new G4VisAttributes(G4Colour::Gray());
visC->SetForceWireframe(true);
logicChamber->SetVisAttributes(visC);

*/
   
    //TODO : Create your desired detectors here
//---------BGO-----------------------------------------------  

	 BGO_SensitiveDetector* sd_BGO = new BGO_SensitiveDetector("BGO_SD");
	 G4SDManager::GetSDMpointer()->AddNewDetector(sd_BGO);
    
	// build Up BGO
	BuildBGODetector(BGO_Material, logicWorld, 10.8 *cm, 10, "Up",G4Colour::White(), sd_BGO);
	// build Down BGO
	BuildBGODetector(BGO_Material, logicWorld, -10.8 *cm, 20, "Down", G4Colour::Yellow(), sd_BGO);    
    
//-------SiCD------------------------------------------------  

	 SiCD_SensitiveDetector* sd_SiCD = new SiCD_SensitiveDetector("SiCD_SD");
	 G4SDManager::GetSDMpointer()->AddNewDetector(sd_SiCD);  
	 
	// Build dE (0.065 mm)
	BuildSiCDDetector(Si, logicWorld,
                  7.0 * cm,
                  (7.+0.00325+0.000001)*cm,           // z-position
                  0.0325 * mm,          // thickness (two sides of 0.0325 mm)
                  0,                   // copy number offset
                  G4Colour::Red(),
                  G4Colour::Yellow(),     // color
                  "dE",sd_SiCD);
    
    	// Building E (1 mm)
	BuildSiCDDetector(Si, logicWorld,
                  7.676625 * cm,
                   7.726625*cm,    // z-position (just behind dE)
                  0.5* mm,            // thicker
                  100,                 // copy number offset to avoid conflicts
                  G4Colour::Blue(),
                  G4Colour::White(),    // color
                  "E",sd_SiCD);   
//-----------------------------------------------------------
    // Logic to Attach sensitive detector to a logical volume
/* BGO_SensitiveDetector* sd_BGO = new BGO_SensitiveDetector("BGO_SD");
 G4SDManager::GetSDMpointer()->AddNewDetector(sd_BGO);
 SiCD_SensitiveDetector* sd_SiCD = new SiCD_SensitiveDetector("SiCD_SD");
 G4SDManager::GetSDMpointer()->AddNewDetector(sd_SiCD);*/
    //Expt_8Be_SensitiveDetector* detector = new Expt_8Be_SensitiveDetector("SensitiveDetector");
    //G4SDManager::GetSDMpointer()->AddNewDetector(detector);
    //logicWorld->SetSensitiveDetector(detector);

    return physWorld;
}
