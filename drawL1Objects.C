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

#include <string>
#include <vector>
#include <iostream>
#include <numeric>

using namespace std;

void Draw3PlotsNoRatio(TH1D* et, TH1D* eta, TH1D* phi, string objName, TLatex* cms, TLatex* cms2, TLatex* zdcLatex)
{
    TCanvas *c = new TCanvas(Form("c_%s", objName.c_str()), Form("c_%s", objName.c_str()), 800, 600);
    c->Divide(3, 1);
    c->cd(1);
    et->SetLineColor(kRed);
    et->GetXaxis()->SetTitle(Form("%s E_T [GeV]", objName.c_str()));
    et->GetXaxis()->SetTitleSize(0.05);
    et->Draw();
    cms->Draw("same");
    cms2->Draw("same");
    zdcLatex->Draw("same");
    c->cd(2);
    eta->SetLineColor(kRed);
    eta->GetXaxis()->SetTitle(Form("%s /eta", objName.c_str()));
    eta->GetXaxis()->SetTitleSize(0.05);
    eta->Draw();
    cms->Draw("same");
    cms2->Draw("same");
    zdcLatex->Draw("same");
    c->cd(3);
    phi->SetLineColor(kRed);
    phi->GetXaxis()->SetTitle(Form("%s /phi", objName.c_str()));
    phi->GetXaxis()->SetTitleSize(0.05);
    phi->Draw();
    cms->Draw("same");
    cms2->Draw("same");
    zdcLatex->Draw("same");

    c->SaveAs(Form("%s_Distributions.pdf", objName.c_str()));
}

void Draw3PlotsRatio(TH1D* hPlus, TH1D* hMinus, string objName, string ZDCSel, TLatex* cms, TLatex* cms2, TLatex* zdcLatex)
{
    TCanvas *c1 = new TCanvas(Form("c_%s_Ratio", objName.c_str()), Form("c_%s_Ratio", objName.c_str()), 800, 600);
    TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
    TPad *pad2 = new TPad("pad2", "pad2", 0, 0.0, 1, 0.3);

    pad1->SetBottomMargin(0);
    pad2->SetTopMargin(0);
    pad2->SetBottomMargin(0.25); // room for x labels

    pad1->Draw();
    pad2->Draw();

    pad1->cd();
    hPlus->GetXaxis()->SetLabelSize(0);
    hPlus->SetLineColor(kRed);
    hPlus->GetXaxis()->SetTitle(Form("%s [GeV]", objName.c_str()));
    hPlus->GetXaxis()->SetTitleSize(0.05);
    hPlus->Draw();
    hMinus->SetLineColor(kBlue);
    hMinus->Draw("same");

    TLegend *legend = new TLegend(0.65, 0.75, 0.88, 0.88);
    legend->AddEntry(hPlus, "0nXn", "l");
    legend->AddEntry(hMinus, "Xn0n", "l");
    legend->Draw("same");
    cms->Draw("same");
    cms2->Draw("same");
    zdcLatex->Draw("same");

    pad2->cd();
    TH1D *hRatioEt = (TH1D *)hPlus->Clone(Form("hRatioEt_%s", objName.c_str()));
    hRatioEt->Divide(hMinus);
    hRatioEt->GetXaxis()->SetTitle(Form("%s [GeV]", objName.c_str()));
    hRatioEt->GetXaxis()->SetTitleSize(0.1);
    hRatioEt->GetYaxis()->SetTitle("0nXn / Xn0n");
    hRatioEt->GetYaxis()->SetTitleSize(0.1);
    hRatioEt->GetYaxis()->SetLabelSize(0.08);
    hRatioEt->GetYaxis()->SetRangeUser(0.8, 1.2);
    hRatioEt->SetLineColor(kBlack);
    hRatioEt->Draw();
    float xmin = hRatioEt->GetXaxis()->GetXmin();
    float xmax = hRatioEt->GetXaxis()->GetXmax();
    TLine *line = new TLine(xmin, 1.0, xmax, 1.0);
    line->SetLineStyle(2);  // dashed (optional)
    line->Draw("same");

    c1->SaveAs(Form("%s_zdc%s_AsymmCheck.pdf", objName.c_str(), ZDCSel.c_str()));
}

int drawL1Objects(char const *input = "L1PhysObjects_Run404394_1_small_TestBin30.root")
{
    gStyle->SetOptTitle(0);
    gStyle->SetOptStat(0);

    string tag = "Run404394";

    TLatex *cms = new TLatex(0.10, 0.95, "#bf{CMS} Run 404394"); 
    cms->SetNDC();
    cms->SetTextSize(0.05);
    cms->SetTextFont(42);
        
    TLatex *internal = new TLatex(0.30, 0.95, "#it{Internal}");
    internal->SetNDC();
    internal->SetTextSize(0.05);
    internal->SetTextFont(42);


    TLatex *cms2 = new TLatex(0.7, 0.95, "2026 PbPb (5.36 TeV)");
    cms2->SetNDC();
    cms2->SetTextSize(0.05);
    cms2->SetTextFont(42);

    int zdcThreshold = 30;

    TLatex *zdcSel = new TLatex(0.61, 0.6, Form("ZDC 0nXn(Xn0n) > %d", zdcThreshold));
    zdcSel->SetNDC();
    zdcSel->SetTextSize(0.05);
    zdcSel->SetTextFont(42);

    string file = input;

    TFile *infile = new TFile(file.c_str(), "READ");
    if (!infile || infile->IsZombie())
    {
        cerr << "Error opening file: " << file << endl;
        return -1;
    }
    TH1D *hegEtP = (TH1D*)infile->Get("hegEtP");
    TH1D *hegEtM = (TH1D*)infile->Get("hegEtM");
    TH1D *hegEtaP = (TH1D *)infile->Get("hegEtaP");
    TH1D *hegEtaM = (TH1D *)infile->Get("hegEtaM");
    TH1D *hegPhiP = (TH1D *)infile->Get("hegPhiP");
    TH1D *hegPhiM = (TH1D *)infile->Get("hegPhiM");
    Draw3PlotsRatio(hegEtP, hegEtM, "EG E_T", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hegEtaP, hegEtaM, "EG #eta", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hegPhiP, hegPhiM, "EG #Phi", "30", cms, cms2, zdcSel);

    TH1D *hjetEtP = (TH1D *)infile->Get("hjetEtP");
    TH1D *hjetEtM = (TH1D *)infile->Get("hjetEtM");
    TH1D *hjetEtaP = (TH1D *)infile->Get("hjetEtaP");
    TH1D *hjetEtaM = (TH1D *)infile->Get("hjetEtaM");
    TH1D *hjetPhiP = (TH1D *)infile->Get("hjetPhiP");
    TH1D *hjetPhiM = (TH1D *)infile->Get("hjetPhiM");
    Draw3PlotsRatio(hjetEtP, hjetEtM, "Jet E_T", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hjetEtaP, hjetEtaM, "Jet #eta", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hjetPhiP, hjetPhiM, "Jet #Phi", "30", cms, cms2, zdcSel);

    TH1D *hmuonEtP = (TH1D *)infile->Get("hmuonEtP");
    TH1D *hmuonEtM = (TH1D *)infile->Get("hmuonEtM");
    TH1D *hmuonEtaP = (TH1D *)infile->Get("hmuonEtaP");
    TH1D *hmuonEtaM = (TH1D *)infile->Get("hmuonEtaM");
    TH1D *hmuonPhiP = (TH1D *)infile->Get("hmuonPhiP");
    TH1D *hmuonPhiM = (TH1D *)infile->Get("hmuonPhiM");
    Draw3PlotsRatio(hmuonEtP, hmuonEtM, "Muon E_T", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hmuonEtaP, hmuonEtaM, "Muon #eta", "30", cms, cms2, zdcSel);
    Draw3PlotsRatio(hmuonPhiP, hmuonPhiM, "Muon #Phi", "30", cms, cms2, zdcSel);

    return 1;
}