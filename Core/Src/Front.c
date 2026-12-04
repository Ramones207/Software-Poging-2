#include "Front.h"
#include "main.h"
#include "Middle.h"
#include "string.h"

char Test_Buffer[1024];

void UART_buffer_Init(void)
{
  for(int i = 0; i < LINE_BUFLEN; i++)
	  input.line_rx_buffer[i] = 0;

  // Buffer resetten voor goeie initialisatie
  input.byte_buffer_rx[0] = 0;
  input.char_counter = 0;
  input.command_execute_flag = FALSE;
}

void Communicatie (void)
  {
    if(input.command_execute_flag == TRUE) // Bericht ontvangen en zorgt er voor dat er niet een nieuw bericht binnen kan komen.
	    {
            printf("Ontvangen bericht: %s\r\n", input.line_rx_buffer); // test voor wat in de buffer komt

            // hier moet de backspace fix komen te staan voor dat die hem copieerd naar de 2e buffer.

            strcpy(Test_Buffer, input.line_rx_buffer);

            ParseData(Test_Buffer);

            
            memset(input.line_rx_buffer, 0, LINE_BUFLEN); // reset de buffer voor volgende bericht
            input.command_execute_flag = FALSE; // Reset flag wanneer bericht klaar is. zodat er een nieuw bericht kan ontvangen worden.
            
          }

    }