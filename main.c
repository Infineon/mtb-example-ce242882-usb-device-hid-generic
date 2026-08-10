/*******************************************************************************
* File Name:   main.c
*
* Description: This is the source code for the USB HID generic code example 
*              application using emUSB device stack for ModusToolbox.
*
* Related Document: See README.md
*
*******************************************************************************
* (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "cybsp.h"
#include "cy_retarget_io.h"
#include "mtb_hal.h"
#include "USB.h"
#include "USB_HID.h"


/*******************************************************************************
* Macros
*******************************************************************************/
/* Vendor ID for Infineon Technologies */
#define VENDOR_ID                       (0x058B)

/* Product ID for HID Generic device */
#define PRODUCT_ID                      (0x0274)

/* Defines the input (device -> host) report size */
#define INPUT_REPORT_SIZE               (64u)

/* Defines the output (Host -> device) report size */
#define OUTPUT_REPORT_SIZE              (64u)

/* Defines the vendor specific page that shall be used, allowed values 
 * 0x00 - 0xff. This value must be identical to HOST application. */
#define VENDOR_PAGE_ID                  (0x12u)

/* Delay in milliseconds to wait for USB connection */
#define USB_CONNECTION_DELAY_MS         (500u)

/*******************************************************************************
 *       Information that are used during enumeration
*******************************************************************************/
static const USB_DEVICE_INFO device_info = 
{
    VENDOR_ID,                              /* VendorId */
    PRODUCT_ID,                             /* ProductId */
    "Infineon Technologies",                /* VendorName */
    "HID 64-byte Generic emUSB device",     /* ProductName */
    "12345678"                              /* SerialNumber */
};

/*******************************************************************************
 *
 *       usb_hid_generic_report
 *
 * This report is generated according to the HID spec and HID Usage Tables
 * specifications given by the USB implementer's forum on their website. 
 *
 * [HID spec] -          Device Class Definition for Human Interface Devices (HID)
 *                       Firmware Specification 5/27/01, Version 1.11
 *                       https://www.usb.org/sites/default/files/hid1_11.pdf
 *
 * [HID Usage Tables] -  HID Usage Tables for Universal Serial Bus (USB)
 *                       Version 1.3
 *                       https://www.usb.org/sites/default/files/hut1_3_0.pdf
 *
 * [HID Descriptor] -    HID Descriptor Tool
 *                       https://www.usb.org/document-library/hid-descriptor-tool
 *
 *******************************************************************************/
static const U8 usb_hid_generic_report[] = 
{
    0x06, VENDOR_PAGE_ID, 0xFF,    /* USAGE_PAGE (Vendor Defined Page 1) */
    0x09, 0x01,                    /* USAGE (Vendor Usage 1) */
    0xa1, 0x01,                    /* COLLECTION (Application) */
    0x05, 0x06,                    /* USAGE_PAGE (Generic Device) */
    0x09, 0x00,                    /* USAGE (Undefined) */
    0x15, 0x00,                    /* LOGICAL_MINIMUM (0) */
    0x26, 0xFF, 0x00,              /* LOGICAL_MAXIMUM (255) */
    0x95, INPUT_REPORT_SIZE,       /* REPORT_COUNT (64) -- Number of packets */
    0x75, 0x08,                    /* REPORT_SIZE (8) -- Size of each packet */
    0x81, 0x02,                    /* INPUT (Data,Var,Abs) */
    0x05, 0x06,                    /* USAGE_PAGE (Generic Device) */
    0x09, 0x00,                    /* USAGE (Undefined) */
    0x15, 0x00,                    /* LOGICAL_MINIMUM (0) */
    0x26, 0xFF, 0x00,              /* LOGICAL_MAXIMUM (255) */
    0x95, OUTPUT_REPORT_SIZE,      /* REPORT_COUNT (64) */
    0x75, 0x08,                    /* REPORT_SIZE (8) */
    0x91, 0x02,                    /* OUTPUT (Data,Var,Abs) */
    0xc0                           /* END_COLLECTION */
};

/*******************************************************************************
* Global Variables
*******************************************************************************/
/* For the Retarget-IO (Debug UART) usage */
static cy_stc_scb_uart_context_t  DEBUG_UART_context;   /* Debug UART context */
static mtb_hal_uart_t DEBUG_UART_hal_obj;               /* Debug UART HAL object */

static int8_t               hid_data_buffer[USB_HS_INT_MAX_PACKET_SIZE];
static USB_HID_HANDLE       hid_instance_handle;

/*******************************************************************************
* Function Prototypes
*******************************************************************************/
static void usbd_hid_init(void);


/*******************************************************************************
* Function Definitions
*******************************************************************************/

/*******************************************************************************
* Function Name: main
********************************************************************************
* Summary:
* This is the main function for CPU. 
*    1. It initializes the emUSB Device stack
*    2. It enumerates a generic HID device. 
*    3. It startes the HID echo functionality.
*
* Parameters:
*  void
*
* Return:
*  int
*
*******************************************************************************/
int main(void)
{
    cy_rslt_t result;
    int8_t check_read = 0;
    int8_t check_write = 0;

    /* Initialize the device and board peripherals */
    result = cybsp_init();
    /* Board init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Initialize the debug UART */
    result = Cy_SCB_UART_Init(DEBUG_UART_HW, &DEBUG_UART_config, &DEBUG_UART_context);
    /* UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }
    Cy_SCB_UART_Enable(DEBUG_UART_HW);

    /* Setup the HAL UART */
    result = mtb_hal_uart_setup(&DEBUG_UART_hal_obj, &DEBUG_UART_hal_config, &DEBUG_UART_context, NULL);
    /* HAL UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Initialize retarget-io to use the debug UART port */
    result = cy_retarget_io_init(&DEBUG_UART_hal_obj);
    /* retarget-io init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
    printf("\x1b[2J\x1b[;H");
    printf("********************************************************************************\r\n");
    printf("emUSB Device: HID generic application\r\n");
    printf("********************************************************************************\r\n");

    /* Enable global interrupts */
    __enable_irq();

    /* Initialize the emUSB device stack */
    USBD_Init();
    printf("APP_LOG: Initialization of USB Device successful\r\n\r\n");

    /* Initialize the endpoint for HID class */
    usbd_hid_init();
    printf("APP_LOG: End Point initialization done\r\n\r\n");

    /* Set the device info for enumeration*/
    USBD_SetDeviceInfo(&device_info);
    printf("APP_LOG: Configured the device information for enumeration \r\n\r\n");

    /* Start the USB stack*/
    USBD_Start();
    printf("\r\nAPP_LOG: USB device stack started\r\n\r\n");

    for (;;)
    {
        /* Waiting for configuration or usb suspended state */
        while ((USBD_GetState() & USB_STAT_SUSPENDED) || !(USBD_GetState() & USB_STAT_CONFIGURED)) 
        {   
            Cy_GPIO_Inv(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN);
            Cy_SysLib_Delay(USB_CONNECTION_DELAY_MS);

            printf("Waiting for connection...\r\n");
        }

        /* Ready to Read and Write HID messages. */
        check_read = USBD_HID_Receive(hid_instance_handle, &hid_data_buffer, OUTPUT_REPORT_SIZE, 1000);
        if (0 < check_read)
        {
            printf("Number of bytes that have been read within the given timeout: %d\r\n", check_read);
        }
        else if(0 == check_read)
        {
            /* No data was received within the given timeout, send NULL data to prevent the host from suspending the device */
            USBD_HID_Write(hid_instance_handle, NULL, 0, 0);
        }
        else
        {
            printf("Failed to read\r\n\r\n");
        }

        /* Ready to Write HID messages */
        if (0 < check_read)
        {
            check_write = USBD_HID_Write(hid_instance_handle, &hid_data_buffer, INPUT_REPORT_SIZE, 0);
            if(INPUT_REPORT_SIZE == check_write)
            {
                printf("Write transfer successfully completed\r\n\r\n");
            }
            else if(0 == check_write)
            {
                printf("Successfully started an asynchronous write transfer or a timeout has occurred and no data was written.\r\n\r\n");
            }
            else if ((0 < check_write) && (check_write < INPUT_REPORT_SIZE))
            {
                printf("Number of bytes that have been written within the given timeout: %d\r\n", check_write);
            }
            else
            {
                printf("Failed to write\r\n\r\n");
            }
        }
    }
}

/***********************************************************************************
 * Function Name: usbd_hid_init
 ***********************************************************************************
 * Summary:
 *  This function initializes the endpoints for HID class and captures the HID 
 *  description form the report descriptor defined in usb_hid_generic_report.
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 **********************************************************************************/
static void usbd_hid_init(void) 
{
    static uint8_t              out_buffer[USB_FS_INT_MAX_PACKET_SIZE];
    USB_HID_INIT_DATA_EX        init_data;
    USB_ADD_EP_INFO             ep_int_in;
    USB_ADD_EP_INFO             ep_int_out;

    memset(&init_data, 0, sizeof(init_data));
    ep_int_in.Flags             = 0;                             /* Flags not used. */
    ep_int_in.InDir             = USB_DIR_IN;                    /* IN direction (Device to Host) */
    ep_int_in.Interval          = 1;                             /* Interval of 125 us (1 ms in full-speed) */
    ep_int_in.MaxPacketSize     = USB_FS_INT_MAX_PACKET_SIZE;    /* Maximum packet size (64 for Interrupt). */
    ep_int_in.TransferType      = USB_TRANSFER_TYPE_INT;         /* Endpoint type - Interrupt. */
    init_data.EPIn = USBD_AddEPEx(&ep_int_in, NULL, 0);

    ep_int_out.Flags            = 0;                             /* Flags not used. */
    ep_int_out.InDir            = USB_DIR_OUT;                   /* OUT direction (Host to Device) */
    ep_int_out.Interval         = 1;                             /* Interval of 125 us (1 ms in full-speed) */
    ep_int_out.MaxPacketSize    = USB_FS_INT_MAX_PACKET_SIZE;    /* Maximum packet size (64 for Interrupt). */
    ep_int_out.TransferType     = USB_TRANSFER_TYPE_INT;         /* Endpoint type - Interrupt. */
    init_data.EPOut = USBD_AddEPEx(&ep_int_out, out_buffer, sizeof(out_buffer));

    init_data.pReport           = usb_hid_generic_report;
    init_data.NumBytesReport    = sizeof(usb_hid_generic_report);
    init_data.pInterfaceName    = "HID raw";
    hid_instance_handle         = USBD_HID_AddEx(&init_data);
}

/* [] END OF FILE */
