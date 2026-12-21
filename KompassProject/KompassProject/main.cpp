
#define NOMINMAX

#include <iostream>
#include <cmath>
#include <Windows.h>
#include <OleAuto.h>
#include <comdef.h>
#include <ksConstants.h>
#include <ldefin2D.h>

#import "C:\\Program Files\\ASCON\\KOMPAS-3D v20\\Bin\\kAPI5.tlb" rename("GetObject", "GetObjectKAPI")

#pragma comment(lib, "Ole32.lib")
#pragma comment(lib, "OleAut32.lib")

using namespace std;
using namespace Kompas6API5;

// ==========================================
// DRAWING PARAMETERS (mm)
// ==========================================

const double SHEET_W = 210.0;
const double SHEET_H = 297.0;

const double CENTER_X = 105.0;
const double CENTER_Y = 148.5;

const double HOLE_RADIUS = 21.0;
const double OUTER_RADIUS = 30.0;
const double CENTER_DISTANCE = 70.0;

const long MAIN_LINE = 1;

// ==========================================
// DRAWING LINE
// ==========================================

bool AddLine(
    ksDocument2DPtr doc,
    double x1, double y1,
    double x2, double y2)
{
    return doc->ksLineSeg(
        x1, y1,
        x2, y2,
        MAIN_LINE) != 0;
}

// ==========================================
// DRAWING TEXT
// ==========================================

bool AddText(
    ksDocument2DPtr doc,
    double x, double y,
    const wchar_t* value)
{
    BSTR str = SysAllocString(value);

    if (str == nullptr)
        return false;

    long result = doc->ksText(
        x,
        y,
        0.0,
        3.5,
        1.0,
        0,
        str);

    SysFreeString(str);

    return result != 0;
}

// ==========================================
// DRAWING ARROW
// ==========================================

bool AddArrow(
    ksDocument2DPtr doc,
    double tipX, double tipY,
    double baseX, double baseY)
{
    double dx = tipX - baseX;
    double dy = tipY - baseY;

    double len = sqrt(dx * dx + dy * dy);

    if (len < 0.001)
        return false;

    double px = -dy / len;
    double py = dx / len;

    const double width = 0.8;

    bool ok = true;

    ok &= AddLine(
        doc,
        tipX, tipY,
        baseX + px * width,
        baseY + py * width);

    ok &= AddLine(
        doc,
        tipX, tipY,
        baseX - px * width,
        baseY - py * width);

    return ok;
}

// ==========================================
// DIMENSION 70 mm
// ==========================================

bool DrawCenterDimension(
    ksDocument2DPtr doc,
    double x1, double x2,
    double y)
{
    bool ok = true;

    const double dimY = y - 43.0;

    // Extension lines
    ok &= AddLine(
        doc,
        x1, y - OUTER_RADIUS,
        x1, dimY);

    ok &= AddLine(
        doc,
        x2, y - OUTER_RADIUS,
        x2, dimY);

    // Dimension line
    ok &= AddLine(
        doc,
        x1 + 3.0, dimY,
        CENTER_X - 5.0, dimY);

    ok &= AddLine(
        doc,
        CENTER_X + 5.0, dimY,
        x2 - 3.0, dimY);

    // Arrowheads
    ok &= AddArrow(
        doc,
        x1, dimY,
        x1 + 3.0, dimY);

    ok &= AddArrow(
        doc,
        x2, dimY,
        x2 - 3.0, dimY);

    // Dimension text
    ok &= AddText(
        doc,
        CENTER_X - 2.5,
        dimY + 1.5,
        L"70");

    return ok;
}

// ==========================================
// DIAMETER DIMENSION Ø42
// ==========================================

bool DrawDiameterDimension(
    ksDocument2DPtr doc,
    double x, double y)
{
    bool ok = true;

    const double d = HOLE_RADIUS * 0.70710678;

    double tipX = x - d;
    double tipY = y + d;

    double endX = x - 27.0;
    double endY = y + 27.0;

    // Leader line
    ok &= AddLine(
        doc,
        tipX, tipY,
        endX, endY);

    // Arrowhead
    ok &= AddArrow(
        doc,
        tipX, tipY,
        tipX - 2.5,
        tipY + 2.5);

    // Diameter text
    ok &= AddText(
        doc,
        endX - 7.0,
        endY + 2.0,
        L"Ø42");

    return ok;
}

// ==========================================
// RADIUS DIMENSION R30
// ==========================================

bool DrawRadiusDimension(
    ksDocument2DPtr doc,
    double x, double y)
{
    bool ok = true;

    const double d = OUTER_RADIUS * 0.70710678;

    double tipX = x + d;
    double tipY = y + d;

    double endX = x + 34.0;
    double endY = y + 34.0;

    // Leader line
    ok &= AddLine(
        doc,
        tipX, tipY,
        endX, endY);

    // Arrowhead
    ok &= AddArrow(
        doc,
        tipX, tipY,
        tipX + 2.5,
        tipY + 2.5);

    // Radius text
    ok &= AddText(
        doc,
        endX + 1.0,
        endY + 1.0,
        L"R30");

    return ok;
}

// ==========================================
// DRAW COMPLETE PART
// ==========================================

bool DrawPart(ksDocument2DPtr doc)
{
    bool ok = true;

    // Hole centers
    const double x1 =
        CENTER_X - CENTER_DISTANCE / 2.0;

    const double x2 =
        CENTER_X + CENTER_DISTANCE / 2.0;

    const double y = CENTER_Y;

    // --------------------------------------
    // 1. OUTER CONTOUR
    // --------------------------------------

    // Upper horizontal line
    ok &= AddLine(
        doc,
        x1, y + OUTER_RADIUS,
        x2, y + OUTER_RADIUS);

    // Lower horizontal line
    ok &= AddLine(
        doc,
        x1, y - OUTER_RADIUS,
        x2, y - OUTER_RADIUS);

    // Left semicircle
    ok &= (doc->ksArcByAngle(
        x1, y,
        OUTER_RADIUS,
        90.0, 270.0,
        1,
        MAIN_LINE) != 0);

    // Right semicircle
    ok &= (doc->ksArcByAngle(
        x2, y,
        OUTER_RADIUS,
        -90.0, 90.0,
        1,
        MAIN_LINE) != 0);

    // --------------------------------------
    // 2. TWO HOLES Ø42
    // --------------------------------------

    ok &= (doc->ksCircle(
        x1, y,
        HOLE_RADIUS,
        MAIN_LINE) != 0);

    ok &= (doc->ksCircle(
        x2, y,
        HOLE_RADIUS,
        MAIN_LINE) != 0);

    // --------------------------------------
    // 3. CENTER MARKS
    // --------------------------------------

    const double mark = 5.0;

    // Left hole
    ok &= AddLine(
        doc,
        x1 - mark, y,
        x1 + mark, y);

    ok &= AddLine(
        doc,
        x1, y - mark,
        x1, y + mark);

    // Right hole
    ok &= AddLine(
        doc,
        x2 - mark, y,
        x2 + mark, y);

    ok &= AddLine(
        doc,
        x2, y - mark,
        x2, y + mark);

    // --------------------------------------
    // 4. DIMENSIONS
    // --------------------------------------

    // Distance between hole centers
    ok &= DrawCenterDimension(
        doc, x1, x2, y);

    // Hole diameter
    ok &= DrawDiameterDimension(
        doc, x1, y);

    // Outer radius
    ok &= DrawRadiusDimension(
        doc, x2, y);

    return ok;
}

// ==========================================
// CREATE KOMPAS DRAWING
// ==========================================

int CreateDrawing()
{
    // Connect to KOMPAS
    Kompas6API5::KompasObjectPtr kompas;

    HRESULT hr = kompas.CreateInstance(
        L"KOMPAS.Application.5");

    if (FAILED(hr) || kompas == nullptr)
    {
        cout << "Cannot connect to KOMPAS-3D!" << endl;
        return 1;
    }

    kompas->Visible = true;

    // --------------------------------------
    // DOCUMENT PARAMETERS
    // --------------------------------------

    Kompas6API5::ksDocumentParamPtr DocumentParam;

    DocumentParam =
        (Kompas6API5::ksDocumentParamPtr)
        kompas->GetParamStruct(ko_DocumentParam);

    if (DocumentParam == nullptr)
    {
        cout << "DocumentParam error!" << endl;
        return 1;
    }

    DocumentParam->Init();
    DocumentParam->type = lt_DocSheetStandart;

    // --------------------------------------
    // SHEET PARAMETERS
    // --------------------------------------

    Kompas6API5::ksSheetParPtr SheetPar;

    SheetPar =
        (Kompas6API5::ksSheetParPtr)
        DocumentParam->GetLayoutParam();

    if (SheetPar == nullptr)
    {
        cout << "SheetPar error!" << endl;
        return 1;
    }

    SheetPar->Init();
    SheetPar->shtType = 1;

    // --------------------------------------
    // STANDARD A4 SHEET
    // --------------------------------------

    Kompas6API5::ksStandartSheetPtr StandartSheet;

    StandartSheet =
        (Kompas6API5::ksStandartSheetPtr)
        SheetPar->GetSheetParam();

    if (StandartSheet == nullptr)
    {
        cout << "StandartSheet error!" << endl;
        return 1;
    }

    StandartSheet->direct = false;
    StandartSheet->format = 4;
    StandartSheet->multiply = 1;

    // --------------------------------------
    // CREATE 2D DOCUMENT
    // --------------------------------------

    Kompas6API5::ksDocument2DPtr Document2D;

    Document2D =
        (Kompas6API5::ksDocument2DPtr)
        kompas->Document2D();

    if (Document2D == nullptr)
    {
        cout << "Document2D error!" << endl;
        return 1;
    }

    BOOL created =
        Document2D->ksCreateDocument(DocumentParam);

    if (!created)
    {
        cout << "Document creation failed!" << endl;
        return 1;
    }

    cout << "Document created successfully!" << endl;

    // --------------------------------------
    // DRAW PART
    // --------------------------------------

    if (!DrawPart(Document2D))
    {
        cout << "Drawing operation failed!" << endl;
        return 1;
    }

    cout << endl;
    cout << "DRAWING COMPLETED SUCCESSFULLY" << endl;
    cout << "Sheet: A4 Portrait" << endl;
    cout << "Hole diameter: 42 mm" << endl;
    cout << "Center distance: 70 mm" << endl;
    cout << "Outer radius: 30 mm" << endl;
    cout << "Position: Sheet center" << endl;

    return 0;
}

// ==========================================
// MAIN
// ==========================================

int main()
{
    HRESULT hr = CoInitialize(NULL);

    if (FAILED(hr))
    {
        cout << "COM initialization failed!" << endl;
        return 1;
    }

    int result = 1;

    try
    {
        result = CreateDrawing();
    }
    catch (const _com_error& e)
    {
        wcout << L"COM ERROR: "
            << e.ErrorMessage() << endl;

        result = 1;
    }
    catch (...)
    {
        cout << "Unknown error!" << endl;
        result = 1;
    }

    CoUninitialize();

    system("pause");

    return result;
}
