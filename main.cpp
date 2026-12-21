
#include <iostream>
#include <Windows.h>
#include <ksConstants.h>
#include <ldefin2D.h>

#import "C:\\Program Files\\ASCON\\KOMPAS-3D v20\\Bin\\kAPI5.tlb"

using namespace std;
using namespace Kompas6API5;

int main()
{
    CoInitialize(NULL);

    Kompas6API5::KompasObjectPtr kompas;
    kompas.CreateInstance(L"KOMPAS.Application.5");

    kompas->Visible = true;

    kompas.Detach();

    CoUninitialize();

    return 0;
}
