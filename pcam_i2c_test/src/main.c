#include <stdio.h>
#include "xil_printf.h"
#include "xparameters.h"
#include "xiicps.h"
#include "sleep.h"

XIicPs Iic; // Instanta pentru controlerul I2C

int main() {
    int Status;
    XIicPs_Config *Config;

    // Asteptam putin sa se stabilizeze semnalele hardware
    usleep(500000); 

    xil_printf("\r\n--- Incepem testul I2C pentru Pcam 5C ---\r\n");

    // 1. Cautam configuratia I2C in parametrii hardware exportati de Vivado
    // 1. Cautam configuratia I2C in parametrii hardware exportati de Vivado
    Config = XIicPs_LookupConfig(0);
    if (NULL == Config) {
        xil_printf("Eroare: Nu s-a gasit configuratia I2C!\r\n");
        return XST_FAILURE;
    }

    // 2. Initializam driver-ul I2C
    Status = XIicPs_CfgInitialize(&Iic, Config, Config->BaseAddress);
    if (Status != XST_SUCCESS) {
        xil_printf("Eroare: Initializarea I2C a esuat!\r\n");
        return XST_FAILURE;
    }

    // 3. Setam viteza de comunicare la 100 kHz (standard mode)
    XIicPs_SetSClk(&Iic, 100000);

    xil_printf("Scanare magistrala I2C pe placa Zybo Z7...\r\n");

    // 4. Bucle pentru a interoga adresele de la 1 la 127
    u8 buffer[1] = {0x00};
    int devices_found = 0;

    for (int addr = 1; addr < 128; addr++) {
        // Trimitem 1 byte de test. Daca hardware-ul exista, va confirma (ACK).
        Status = XIicPs_MasterSendPolled(&Iic, buffer, 1, addr);
        if (Status == XST_SUCCESS) {
            xil_printf("  -> Gasit dispozitiv I2C la adresa: 0x%02X\r\n", addr);
            devices_found++;
        }
    }

    if (devices_found == 0) {
        xil_printf("Nu s-a gasit niciun dispozitiv. Verifica pinii in Vivado si conectorul panglica!\r\n");
    } else {
        xil_printf("Scanare completata. S-au gasit %d dispozitive.\r\n", devices_found);
        xil_printf("Nota: Senzorul Pcam 5C (OV5640) trebuie sa raspunda la 0x3C.\r\n");
    }

    xil_printf("--- Test finalizat ---\r\n");
    return 0;
}