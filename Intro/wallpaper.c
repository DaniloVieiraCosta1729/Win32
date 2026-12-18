#include <windows.h>

int WINAPI wWinMain(HINSTANCE hins, HINSTANCE hprev, PWSTR arg, int cmd)
{
    SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (void *)"C:\\Users\\Pichau\\OneDrive\\Imagens",SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

    return 0; 
}
