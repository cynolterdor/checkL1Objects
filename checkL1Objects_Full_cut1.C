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

int checkL1Objects_Full_cut1(char const *input = "/eos/cms/store/group/phys_heavyions/cmcginn/Run2026/PhysicsHIForward*/404/394/*L1*.root")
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
    TH1D *hegEtPCut = new TH1D("hegEtPCut", "EG Plus ZDC E_T cut", 40, 0, 20);
    TH1D *hegEtaPCut = new TH1D("hegEtaPCut", "EG Plus Eta ZDC E_T cut", 50, -5, 5);
    TH1D *hegPhiPCut = new TH1D("hegPhiPCut", "EG Phi Plus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hegEtMCut = new TH1D("hegEtMCut", "EG Et Minus, ZDC E_T cut", 40, 0, 20);
    TH1D *hegEtaMCut = new TH1D("hegEtaMCut", "EG Eta Minus, ZDC E_T cut", 50, -5, 5);
    TH1D *hegPhiMCut = new TH1D("hegPhiMCut", "EG Phi Minus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());

    TTreeReaderValue<vector<float>> jetEt(l1UpgradeReader, "jetEt");
    TTreeReaderValue<vector<float>> jetEta(l1UpgradeReader, "jetEta");
    TTreeReaderValue<vector<float>> jetPhi(l1UpgradeReader, "jetPhi");

    TH1D *hjetEtP = new TH1D("hjetEtP", "Jet Et Plus", 80, 0, 80);
    TH1D *hjetEtaP = new TH1D("hjetEtaP", "Jet Eta Plus", 50, -5, 5);
    TH1D *hjetPhiP = new TH1D("hjetPhiP", "Jet Phi Plus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hjetEtM = new TH1D("hjetEtM", "Jet Et Minus", 80, 0, 80);
    TH1D *hjetEtaM = new TH1D("hjetEtaM", "Jet Eta Minus", 50, -5, 5);
    TH1D *hjetPhiM = new TH1D("hjetPhiM", "Jet Phi Minus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hjetEtPCut = new TH1D("hjetEtPCut", "Jet Et Plus, ZDC E_T cut", 80, 0, 80);
    TH1D *hjetEtaPCut = new TH1D("hjetEtaPCut", "Jet Eta Plus, ZDC E_T cut", 50, -5, 5);
    TH1D *hjetPhiPCut = new TH1D("hjetPhiPCut", "Jet Phi Plus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hjetEtMCut = new TH1D("hjetEtMCut", "Jet Et Minus, ZDC E_T cut", 80, 0, 80);
    TH1D *hjetEtaMCut = new TH1D("hjetEtaMCut", "Jet Eta Minus, ZDC E_T cut", 50, -5, 5);
    TH1D *hjetPhiMCut = new TH1D("hjetPhiMCut", "Jet Phi Minus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());

    TTreeReaderValue<vector<float>> muonEt(l1UpgradeReader, "muonEt");
    TTreeReaderValue<vector<float>> muonEta(l1UpgradeReader, "muonEta");
    TTreeReaderValue<vector<float>> muonPhi(l1UpgradeReader, "muonPhi");

    TH1D *hmuonEtP = new TH1D("hmuonEtP", "Muon Et Plus", 60, 0, 60);
    TH1D *hmuonEtaP = new TH1D("hmuonEtaP", "Muon Eta Plus", 50, -5, 5);
    TH1D *hmuonPhiP = new TH1D("hmuonPhiP", "Muon Phi Plus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hmuonEtM = new TH1D("hmuonEtM", "Muon Et Minus", 60, 0, 60);
    TH1D *hmuonEtaM = new TH1D("hmuonEtaM", "Muon Eta Minus", 50, -5, 5);
    TH1D *hmuonPhiM = new TH1D("hmuonPhiM", "Muon Phi Minus", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hmuonEtPCut = new TH1D("hmuonEtPCut", "Muon Et Plus, ZDC E_T cut", 60, 0, 60);
    TH1D *hmuonEtaPCut = new TH1D("hmuonEtaPCut", "Muon Eta Plus, ZDC E_T cut", 50, -5, 5);
    TH1D *hmuonPhiPCut = new TH1D("hmuonPhiPCut", "Muon Phi Plus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());
    TH1D *hmuonEtMCut = new TH1D("hmuonEtMCut", "Muon Et Minus, ZDC E_T cut", 60, 0, 60);
    TH1D *hmuonEtaMCut = new TH1D("hmuonEtaMCut", "Muon Eta Minus, ZDC E_T cut", 50, -5, 5);
    TH1D *hmuonPhiMCut = new TH1D("hmuonPhiMCut", "Muon Phi Minus, ZDC E_T cut", 30, -TMath::Pi(), TMath::Pi());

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
        if (!dcs.isGood(*run, *lumi)) continue;
        int zdcThreshold = 50;
        bool passPlus = (*sumZDCIEt)[4]*2 > zdcThreshold;
        bool passMinus = (*sumZDCIEt)[5]*2 > zdcThreshold;

        FillIf(passPlus,  hZDCP, *sumPlus);
        FillIf(passMinus, hZDCM, *sumMinus);
        //change here for different cuts
        int egCut = 2; //2 5 8 15 21 30 40
        int jetCut = 8; //8 12 16 20 (24 32)
        int muonCut = 3; //3 5 7 (9 11 13)
        for (Long64_t j = 0; j < egEt->size(); j++)
        {
            FillIf(passPlus, hegEtP, egEt->at(j));
            FillIf(passPlus, hegEtaP, egEta->at(j));
            FillIf(passPlus, hegPhiP, egPhi->at(j));
            FillIf(passMinus, hegEtM, egEt->at(j));
            FillIf(passMinus, hegEtaM, egEta->at(j));
            FillIf(passMinus, hegPhiM, egPhi->at(j));
            float maxValeg = *std::max_element(egEt->begin(), egEt->end());
            FillIf(passPlus && maxValeg > egCut, hegEtPCut, egEt->at(j));
            FillIf(passPlus && maxValeg > egCut, hegEtaPCut, egEta->at(j));
            FillIf(passPlus && maxValeg > egCut, hegPhiPCut, egPhi->at(j));
            FillIf(passMinus && maxValeg > egCut, hegEtMCut, egEt->at(j));
            FillIf(passMinus && maxValeg > egCut, hegEtaMCut, egEta->at(j));
            FillIf(passMinus && maxValeg > egCut, hegPhiMCut, egPhi->at(j));
        }
        for (Long64_t j = 0; j < jetEt->size(); j++)
        {
            FillIf(passPlus, hjetEtP, jetEt->at(j));
            FillIf(passPlus, hjetEtaP, jetEta->at(j));
            FillIf(passPlus, hjetPhiP, jetPhi->at(j));
            FillIf(passMinus, hjetEtM, jetEt->at(j));
            FillIf(passMinus, hjetEtaM, jetEta->at(j));
            FillIf(passMinus, hjetPhiM, jetPhi->at(j));
            float maxValjet = *std::max_element(jetEt->begin(), jetEt->end());
            FillIf(maxValjet > jetCut && passPlus, hjetEtPCut, jetEt->at(j));
            FillIf(maxValjet > jetCut && passPlus, hjetEtaPCut, jetEta->at(j));
            FillIf(maxValjet > jetCut && passPlus, hjetPhiPCut, jetPhi->at(j));
            FillIf(maxValjet > jetCut && passMinus, hjetEtMCut, jetEt->at(j));
            FillIf(maxValjet > jetCut && passMinus, hjetEtaMCut, jetEta->at(j));
            FillIf(maxValjet > jetCut && passMinus, hjetPhiMCut, jetPhi->at(j));
        }
        for (Long64_t j = 0; j < muonEt->size(); j++)
        {
            FillIf(passPlus, hmuonEtPCut, muonEt->at(j));
            FillIf(passPlus, hmuonEtaPCut, muonEta->at(j));
            FillIf(passPlus, hmuonPhiPCut, muonPhi->at(j));
            FillIf(passMinus, hmuonEtMCut, muonEt->at(j));
            FillIf(passMinus, hmuonEtaMCut, muonEta->at(j));
            FillIf(passMinus, hmuonPhiMCut, muonPhi->at(j));
            float maxValmuon = *std::max_element(muonEt->begin(), muonEt->end());
            FillIf(passPlus && maxValmuon > muonCut, hmuonEtPCut, muonEt->at(j));
            FillIf(passPlus && maxValmuon > muonCut, hmuonEtaPCut, muonEta->at(j));
            FillIf(passPlus && maxValmuon > muonCut, hmuonPhiPCut, muonPhi->at(j));
            FillIf(passMinus && maxValmuon > muonCut, hmuonEtMCut, muonEt->at(j));
            FillIf(passMinus && maxValmuon > muonCut, hmuonEtaMCut, muonEta->at(j));
            FillIf(passMinus && maxValmuon > muonCut, hmuonPhiMCut, muonPhi->at(j));
        }
    }

    TFile *outfile = new TFile(Form("checkL1ObjectFull_noCut_%s_.root", tag.c_str()), "RECREATE");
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

    TFile *outfileCuts = new TFile(Form("L1PhysObjects_%s_1_zdc50_Full_Cuts_2_8_3.root", tag.c_str()), "RECREATE");
    outfileCuts->cd();
    hegEtPCut->Write();
    hegEtaPCut->Write();
    hegPhiPCut->Write();
    hegEtMCut->Write();
    hegEtaMCut->Write();
    hegPhiMCut->Write();
    hjetEtPCut->Write();
    hjetEtaPCut->Write();
    hjetPhiPCut->Write();
    hjetEtMCut->Write();
    hjetEtaMCut->Write();
    hjetPhiMCut->Write();
    hmuonEtPCut->Write();
    hmuonEtaPCut->Write();
    hmuonPhiPCut->Write();
    hmuonEtMCut->Write();
    hmuonEtaMCut->Write();
    hmuonPhiMCut->Write();
    outfileCuts->Close();

    return 1;
}