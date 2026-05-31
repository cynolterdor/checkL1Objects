#include "TFile.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"
#include "TTreeReaderArray.h"

#include "TDirectory.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TChain.h"

#include "TMath.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TLegend.h"

#include "JSON_handler.h"

#include <string>
#include <vector>
#include <iostream>
#include <numeric>

using namespace std;

void GetFiles(char const *input, vector<string> &files)
{
    TSystemDirectory dir(input, input);
    TList *list = dir.GetListOfFiles();

    if (list)
    {
        TSystemFile *file;
        string fname;
        TIter next(list);
        while ((file = (TSystemFile *)next()))
        {
            fname = file->GetName();

            if (file->IsDirectory() && (fname.find(".") == string::npos))
            {
                string newDir = string(input) + fname + "/";
                GetFiles(newDir.c_str(), files);
            }
            else if ((fname.find(".root") != string::npos))
            {
                files.push_back(string(input) + fname);
                cout << files.back() << endl;
            }
        }
        return;
    }
}

void FillChain(TChain &chain, vector<string> &files)
{
    for (auto file : files)
    {
        chain.Add(file.c_str());
    }
}

void FillChainSingleFile(TChain &chain, string &file)
{
    chain.Add(file.c_str());
}

template <typename T>
inline void FillIf(bool cond, TH1* h, const T& value)
{
    if (cond) h->Fill(value);
}

int checkL1Objects_lessStat(char const *input = "/eos/cms/store/group/phys_heavyions/cmcginn/Run2026/PhysicsHIForward*/404/394/*L1*.root")
{
    gStyle->SetOptTitle(0);
    gStyle->SetOptStat(0);

    string tag = "Run404394";

    TLatex *cms = new TLatex(0.10, 0.9, "#bf{CMS} Run 404394");
    cms->SetNDC();
    cms->SetTextSize(0.05);
    cms->SetTextFont(42);

    TLatex *cms2 = new TLatex(0.61, 0.9, "2026 PbPb (6.8 TeV)");
    cms2->SetNDC();
    cms2->SetTextSize(0.05);
    cms2->SetTextFont(42);

    string file = input;

    TChain zdcChain("zdcanalyzer/zdcrechit");
    FillChainSingleFile(zdcChain, file);
    TTreeReader zdcReader(&zdcChain);

    string leafName_p = "sumPlus";
    string leafName_m = "sumMinus";
    TTreeReaderValue<float> sumPlus(zdcReader, leafName_p.c_str());
    TTreeReaderValue<float> sumMinus(zdcReader, leafName_m.c_str());

    TH1D *hZDCP = new TH1D("hZDCP", "ZDC Plus", 500, 0, 15000);
    TH1D *hZDCM = new TH1D("hZDCM", "ZDC Minus", 500, 0, 15000);

    TChain eventChain("l1EventTree/L1EventTree");
    FillChainSingleFile(eventChain, file);
    TTreeReader eventReader(&eventChain);
    TTreeReaderValue<unsigned int> run(eventReader, "run");
    TTreeReaderValue<unsigned int> lumi(eventReader, "lumi");

    TChain l1UpgradeChain("l1UpgradeTree/L1UpgradeTree");
    FillChainSingleFile(l1UpgradeChain, file);
    TTreeReader l1UpgradeReader(&l1UpgradeChain);

    TTreeReaderValue<vector<float>> egEt(l1UpgradeReader, "egEt");
    TTreeReaderValue<vector<float>> egEta(l1UpgradeReader, "egEta");
    TTreeReaderValue<vector<float>> egPhi(l1UpgradeReader, "egPhi");
    TTreeReaderValue<vector<short>> sumZDCIEt(l1UpgradeReader, "sumZDCIEt");

    TH1D *hegEtP = new TH1D("hegEtP", "EG Et Plus", 40, 0, 20);
    TH1D *hegEtaP = new TH1D("hegEtaP", "EG Eta Plus", 50, -5, 5);
    TH1D *hegPhiP = new TH1D("hegPhiP", "EG Phi Plus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hegEtM = new TH1D("hegEtM", "EG Et Minus", 40, 0, 20);
    TH1D *hegEtaM = new TH1D("hegEtaM", "EG Eta Minus", 50, -5, 5);
    TH1D *hegPhiM = new TH1D("hegPhiM", "EG Phi Minus", 30, -TMath::Pi(), TMath::Pi());

    TTreeReaderValue<vector<float>> jetEt(l1UpgradeReader, "jetEt");
    TTreeReaderValue<vector<float>> jetEta(l1UpgradeReader, "jetEta");
    TTreeReaderValue<vector<float>> jetPhi(l1UpgradeReader, "jetPhi");

    TH1D *hjetEtP = new TH1D("hjetEtP", "Jet Et Plus", 80, 0, 80);
    TH1D *hjetEtaP = new TH1D("hjetEtaP", "Jet Eta Plus", 50, -5, 5);
    TH1D *hjetPhiP = new TH1D("hjetPhiP", "Jet Phi Plus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hjetEtM = new TH1D("hjetEtM", "Jet Et Minus", 80, 0, 80);
    TH1D *hjetEtaM = new TH1D("hjetEtaM", "Jet Eta Minus", 50, -5, 5);
    TH1D *hjetPhiM = new TH1D("hjetPhiM", "Jet Phi Minus", 30, -TMath::Pi(), TMath::Pi());

    TTreeReaderValue<vector<float>> muonEt(l1UpgradeReader, "muonEt");
    TTreeReaderValue<vector<float>> muonEta(l1UpgradeReader, "muonEta");
    TTreeReaderValue<vector<float>> muonPhi(l1UpgradeReader, "muonPhi");

    TH1D *hmuonEtP = new TH1D("hmuonEtP", "Muon Et Plus", 60, 0, 60);
    TH1D *hmuonEtaP = new TH1D("hmuonEtaP", "Muon Eta Plus", 50, -5, 5);
    TH1D *hmuonPhiP = new TH1D("hmuonPhiP", "Muon Phi Plus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hmuonEtM = new TH1D("hmuonEtM", "Muon Et Minus", 60, 0, 60);
    TH1D *hmuonEtaM = new TH1D("hmuonEtaM", "Muon Eta Minus", 50, -5, 5);
    TH1D *hmuonPhiM = new TH1D("hmuonPhiM", "Muon Phi Minus", 30, -TMath::Pi(), TMath::Pi());

    Long64_t totalEvents = zdcChain.GetEntries();

    string jsonPath = "/eos/cms/store/group/phys_heavyions/2026_DCS_JSON_Preliminary/DCS2026_latest.json";
    JSON_handler dcs;

    for (Long64_t i = 0; i < totalEvents; i++)
    {
        if (i % 1000000 == 0)
            cout << "Processing event " << i << "/" << totalEvents << endl;
        zdcReader.Next();
        l1UpgradeReader.Next();
        eventReader.Next();
        if (dcs.isGood(*run, *lumi)) continue; else cout << "Event " << i << " with Run " << *run << " and Lumi " << *lumi << " is rejected by JSON" << endl;
        int zdcThreshold = 50;
        bool passPlus = (*sumZDCIEt)[4]*2 > zdcThreshold;
        bool passMinus = (*sumZDCIEt)[5]*2 > zdcThreshold;

        FillIf(passPlus,  hZDCP, *sumPlus);
        FillIf(passMinus, hZDCM, *sumMinus);
        for (Long64_t j = 0; j < egEt->size(); j++)
        {
            FillIf(passPlus, hegEtP, egEt->at(j));
            FillIf(passPlus, hegEtaP, egEta->at(j));
            FillIf(passPlus, hegPhiP, egPhi->at(j));
            FillIf(passMinus, hegEtM, egEt->at(j));
            FillIf(passMinus, hegEtaM, egEta->at(j));
            FillIf(passMinus, hegPhiM, egPhi->at(j));
        }
        for (Long64_t j = 0; j < jetEt->size(); j++)
        {
            FillIf(passPlus, hjetEtP, jetEt->at(j));
            FillIf(passPlus, hjetEtaP, jetEta->at(j));
            FillIf(passPlus, hjetPhiP, jetPhi->at(j));
            FillIf(passMinus, hjetEtM, jetEt->at(j));
            FillIf(passMinus, hjetEtaM, jetEta->at(j));
            FillIf(passMinus, hjetPhiM, jetPhi->at(j));
        }
        for (Long64_t j = 0; j < muonEt->size(); j++)
        {
            FillIf(passPlus, hmuonEtP, muonEt->at(j));
            FillIf(passPlus, hmuonEtaP, muonEta->at(j));
            FillIf(passPlus, hmuonPhiP, muonPhi->at(j));
            FillIf(passMinus, hmuonEtM, muonEt->at(j));
            FillIf(passMinus, hmuonEtaM, muonEta->at(j));
            FillIf(passMinus, hmuonPhiM, muonPhi->at(j));
        }
    }

    TFile *outfile = new TFile(Form("L1PhysObjects_%s_1_zdc50_fullStat.root", tag.c_str()), "RECREATE");
    outfile->cd();
    hZDCP->Write();
    hZDCM->Write();
    hegEtP->Write();
    hegEtaP->Write();
    hegPhiP->Write();
    hegEtM->Write();
    hegEtaM->Write();
    hegPhiM->Write();
    hjetEtP->Write();
    hjetEtaP->Write();
    hjetPhiP->Write();
    hjetEtM->Write();
    hjetEtaM->Write();
    hjetPhiM->Write();
    hmuonEtP->Write();
    hmuonEtaP->Write();
    hmuonPhiP->Write();
    hmuonEtM->Write();
    hmuonEtaM->Write();
    hmuonPhiM->Write();
    outfile->Close();

    return 1;
}