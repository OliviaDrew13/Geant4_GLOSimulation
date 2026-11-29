
#include "EventAction.hh"
#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4RunManager.hh"

#include "RunAction.hh"
#include "PrimaryGeneratorAction.hh"

namespace CsI
// Taken from example B1
{


EventAction::EventAction(RunAction* runAction) : fRunAction(runAction) {}


void EventAction::BeginOfEventAction(const G4Event*)
{
	//zeroing the values at the beginning of the event
	//REQUIRED!!
	
  //scintillator
  fEdep = 0.;
  fScintillationPhotons = 0.;
  fEdepComp=0.;
  fEdepPhotElec=0;
  fScintPhotonEdep = 0.;
  fAbsorpedPhotonsScint = 0.;
  //glass
  fEdepGlassTot = 0.;
  fGlassPhotonEdep = 0.;
  fAbsorpedPhotonsGlass = 0.;
  //ITO
  fEdepITOTot = 0.;
  fITOPhotonEdep = 0.;
  fAbsorpedPhotonsITO = 0.;
  //silicon
  fSiPhotonEdep = 0.;
  fEdepSiTot = 0.;
  fAbsorpedPhotons = 0.;
  //Al Back
  fEdepAlBackTot = 0.;
}


void EventAction::EndOfEventAction(const G4Event* event)
{
  // accumulate statistics in run action
  //intial particle energy
  const auto generatorAction = static_cast<const PrimaryGeneratorAction*>( 
  G4RunManager::GetRunManager()->GetUserPrimaryGeneratorAction());
  const G4ParticleGun* particleGun = generatorAction->GetParticleGun();
  G4double particleEnergy = particleGun->GetParticleEnergy();
  //scintillator
  fRunAction->AddEdep(fEdep);
  fRunAction->AddScintillationPhoton(fScintillationPhotons);
  fRunAction->AddEdepComp(fEdepComp);
  fRunAction->AddEdepPhotElec(fEdepPhotElec);
  fRunAction->AddScintPhotonEdep(fScintPhotonEdep);
  fRunAction->AddAbsorpedPhotonScint(fAbsorpedPhotonsScint);
  //glass
  fRunAction->AddEdepGlassTotal(fEdepGlassTot);
  fRunAction->AddGlassPhotonEdep(fGlassPhotonEdep);
  fRunAction->AddAbsorpedPhotonGlass(fAbsorpedPhotonsGlass);
  //ITO
  fRunAction->AddEdepITOTotal(fEdepITOTot);
  fRunAction->AddITOPhotonEdep(fITOPhotonEdep);
  fRunAction->AddAbsorpedPhotonITO(fAbsorpedPhotonsITO);
  //silicon
  fRunAction->AddSiPhotonEdep(fSiPhotonEdep);
  fRunAction->AddEdepSiliconTotal(fEdepSiTot);
  fRunAction->AddAbsorpedPhoton(fAbsorpedPhotons);
  //AlBack
  fRunAction->AddEdepAlBackTotal(fEdepAlBackTot);
  
  G4int eventID = event->GetEventID();

//appending data to tuples
//overallenergy deposition
  auto analysisManager = G4AnalysisManager::Instance();
  
  //~ analysisManager->FillNtupleIColumn(0,0, eventID); //run number
  //~ analysisManager->FillNtupleDColumn(0,1, particleEnergy); //gamma energy
  //~ analysisManager->FillNtupleDColumn(0,2, fEdep); //total energy deposited in scint
  //~ analysisManager->FillNtupleDColumn(0,3, fEdepComp); //total energy deposited in scint by compton scattering
  //~ analysisManager->FillNtupleDColumn(0,4, fEdepPhotElec); //total energy deposited in scint by photoelectric effect
  //~ analysisManager->FillNtupleDColumn(0,5, fScintPhotonEdep);//energy deposted in scint by optical photons <-fail?
  //~ analysisManager->FillNtupleIColumn(0,6, fScintillationPhotons);//total number of scintillation photons produced
  //~ analysisManager->FillNtupleIColumn(0,7, fAbsorpedPhotonsScint);//number of optical photons absorbed by scintillator
  //~ analysisManager->AddNtupleRow(0);
  
  //~ analysisManager->FillNtupleIColumn(1,0, eventID); //run number
  //~ analysisManager->FillNtupleDColumn(1,1, particleEnergy); //gamma energy
  //~ analysisManager->FillNtupleDColumn(1,2, fEdepGlassTot);//total energy deposited in glass
  //~ analysisManager->FillNtupleDColumn(1,3, fGlassPhotonEdep);//energy deposited in glass by optical photons
  //~ analysisManager->FillNtupleDColumn(1,4, fEdepITOTot);//total energy deposited in ITO
  //~ analysisManager->FillNtupleDColumn(1,5, fITOPhotonEdep);//energy deposited in ITO by optical photons
  //~ analysisManager->FillNtupleDColumn(1,6, fEdepSiTot);//total energy deposited in Si
  //~ analysisManager->FillNtupleDColumn(1,7, fSiPhotonEdep);//energy deposited in Si by optical photons
  //~ analysisManager->FillNtupleDColumn(1,8, fEdepAlBackTot);//total energy deposited in Al
  //~ analysisManager->FillNtupleIColumn(1,9, fAbsorpedPhotonsGlass);//number of optical photons absorbed by glass
  //~ analysisManager->FillNtupleIColumn(1,10, fAbsorpedPhotonsITO);//number of optical photons absorbed by ITO
  //~ analysisManager->FillNtupleIColumn(1,11, fAbsorpedPhotons);//number of optical photons absorbed by Si
  //~ analysisManager->AddNtupleRow(1);
  
  
  analysisManager->FillNtupleIColumn(0,0, eventID); //run number
  analysisManager->FillNtupleDColumn(0,1, particleEnergy); //gamma energy
  analysisManager->FillNtupleDColumn(0,2, fEdep); //total energy deposited in scint
  analysisManager->FillNtupleDColumn(0,3, fEdepComp); //total energy deposited in scint by compton scattering
  analysisManager->FillNtupleDColumn(0,4, fEdepPhotElec); //total energy deposited in scint by photoelectric effect
  analysisManager->FillNtupleDColumn(0,5, fScintPhotonEdep);//energy deposted in scint by optical photons
  analysisManager->FillNtupleDColumn(0,6, fEdepGlassTot);//total energy deposited in glass
  analysisManager->FillNtupleDColumn(0,7, fGlassPhotonEdep);//energy deposited in glass by optical photons
  analysisManager->FillNtupleDColumn(0,8, fEdepITOTot);//total energy deposited in ITO
  analysisManager->FillNtupleDColumn(0,9, fITOPhotonEdep);//energy deposited in ITO by optical photons
  analysisManager->FillNtupleDColumn(0,10, fEdepSiTot);//total energy deposited in Si
  analysisManager->FillNtupleDColumn(0,11, fSiPhotonEdep);//energy deposited in Si by optical photons
  analysisManager->FillNtupleDColumn(0,12, fEdepAlBackTot);//total energy deposited in Al
  analysisManager->FillNtupleIColumn(0,13, fScintillationPhotons);//total number of scintillation photons produced
  analysisManager->FillNtupleIColumn(0,14, fAbsorpedPhotonsScint);//number of optical photons absorbed by scintillator
  analysisManager->FillNtupleIColumn(0,15, fAbsorpedPhotonsGlass);//number of optical photons absorbed by glass
  analysisManager->FillNtupleIColumn(0,16, fAbsorpedPhotonsITO);//number of optical photons absorbed by ITO
  analysisManager->FillNtupleIColumn(0,17, fAbsorpedPhotons);//number of optical photons absorbed by Si
  analysisManager->AddNtupleRow(0);
  //What this does: Each event ends with one new row in the CSV containing the total energy deposited in the scoring volume during that event.
}

} 
