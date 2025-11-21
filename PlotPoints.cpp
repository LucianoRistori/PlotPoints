#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cctype>

#include "../common/Points.h"

#include "TApplication.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TH1D.h"
#include "TH1F.h"
#include "TStyle.h"
#include "TPad.h"
#include "TColor.h"
#include "TLatex.h"
#include "TFile.h"

static std::string extractNumber(const std::string &label) {
    std::string num;
    for (char c : label) {
        if (std::isdigit(static_cast<unsigned char>(c))) num.push_back(c);
    }
    if (num.empty()) return "?";
    return num;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: PlotPoints file1 [file2 ... fileN]\n";
        return 1;
    }

    int nFiles = argc - 1;
    std::vector<std::vector<Point>> allPoints(nFiles);

    // Read all files
    for (int f = 0; f < nFiles; ++f) {
        std::string fname = argv[f + 1];
        allPoints[f] = readPoints(fname, 3);
        if (allPoints[f].empty()) {
            std::cerr << "Error: file " << fname << " produced no points.\n";
            return 1;
        }
    }

    // Colors
    int colors[] = {
        kBlack, kRed, kBlue, kGreen+2, kMagenta,
        kCyan+1, kOrange+7, kViolet+1, kAzure+2, kGray+2
    };
    int nColors = sizeof(colors)/sizeof(int);

    // ROOT application
    TApplication app("app", &argc, argv);

    // ROOT output file
    TFile outfile("PlotPoints.root", "RECREATE");

    // ============================================
    // 1. XY CANVAS (1200x1200)
    // ============================================

    TCanvas* cXY = new TCanvas("XY", "XY Scatter", 1200, 1200);

    // Determine global XY range
    double globalXmin = 1e99, globalXmax = -1e99;
    double globalYmin = 1e99, globalYmax = -1e99;

    std::vector<TGraph*> graphsXY(nFiles);

    for (int f = 0; f < nFiles; ++f) {
        int N = allPoints[f].size();
        std::vector<double> X(N), Y(N);

        for (int i = 0; i < N; ++i) {
            X[i] = allPoints[f][i].coords[0];
            Y[i] = allPoints[f][i].coords[1];

            if (X[i] < globalXmin) globalXmin = X[i];
            if (X[i] > globalXmax) globalXmax = X[i];
            if (Y[i] < globalYmin) globalYmin = Y[i];
            if (Y[i] > globalYmax) globalYmax = Y[i];
        }

        graphsXY[f] = new TGraph(N, &X[0], &Y[0]);
        graphsXY[f]->SetMarkerStyle(20);
        graphsXY[f]->SetMarkerSize(0.8);
        graphsXY[f]->SetMarkerColor(colors[f % nColors]);
    }

    // Equal scale in X and Y
    double dx = globalXmax - globalXmin;
    double dy = globalYmax - globalYmin;
    double d = (dx > dy ? dx : dy) * 1.05;

    double cx = 0.5 * (globalXmax + globalXmin);
    double cy = 0.5 * (globalYmax + globalYmin);

    double xmin = cx - d/2;
    double xmax = cx + d/2;
    double ymin = cy - d/2 - 0.1*d;
    double ymax = cy + d/2 + 0.1*d;

    TH1F* fxy = cXY->DrawFrame(xmin, ymin, xmax, ymax, "XY Scatter;X;Y");

    for (int f = 0; f < nFiles; ++f)
        graphsXY[f]->Draw("P SAME");

    // Labels above each point
    double yOffset = 0.01 * (ymax - ymin);

    for (int f = 0; f < nFiles; ++f) {
        int N = allPoints[f].size();
        for (int i = 0; i < N; ++i) {
            double x = allPoints[f][i].coords[0];
            double y = allPoints[f][i].coords[1];
            std::string nstr = extractNumber(allPoints[f][i].label);

            TLatex* t = new TLatex(x, y + yOffset, nstr.c_str());
            t->SetTextSize(0.02);
            t->SetTextColor(colors[f % nColors]);
            t->SetTextAlign(21);
            t->Draw("SAME");
        }
    }

    cXY->Write();      // Save XY canvas


    // ============================================
    // 2. ONE Z CANVAS PER FILE (500x500)
    // ============================================

    for (int f = 0; f < nFiles; ++f) {
        char cname[64];
        snprintf(cname, sizeof(cname), "Z_%d", f+1);

        TCanvas* cZ = new TCanvas(cname, cname, 500, 500);
        cZ->cd();

        // Determine Z min/max
        double zmin = 1e99, zmax = -1e99;

        for (const auto& p : allPoints[f]) {
            double z = p.coords[2];
            if (z < zmin) zmin = z;
            if (z > zmax) zmax = z;
        }

        // -------------------------------------------
        // Equal-Z fix:
        // If all Z values identical → expand artificially
        // -------------------------------------------
        if (std::fabs(zmax - zmin) < 1e-12) {
            zmin -= 1.0;
            zmax += 1.0;
        }

        double dz = zmax - zmin;
        if (dz <= 0) dz = 1.0;

        zmin -= 0.05 * dz;
        zmax += 0.05 * dz;

        char hname[64];
        snprintf(hname, sizeof(hname), "hZ_%d", f+1);

        TH1D* h = new TH1D(hname, "", 50, zmin, zmax);

        for (const auto& p : allPoints[f])
            h->Fill(p.coords[2]);

        h->SetLineColor(colors[f % nColors]);
        h->SetLineWidth(2);

        char title[128];
        snprintf(title, sizeof(title),
                 "Z Histogram for file %d;Z;Counts", f+1);
        h->SetTitle(title);

        h->Draw("HIST");

        cZ->Modified();
        cZ->Update();
        cZ->Write();     // Save Z canvas
    }

    //outfile.Close();
    app.Run();
    outfile.Close();
    return 0;
}
