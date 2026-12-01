// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A459B9887289029300DE5376990ECD78239CA235D0C2A803E14C8467ECA147CACC8E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E1568F48E38B14AEF3F474BF03F3D7EDC854889427861E93CFC5F83C4E2B772F169C873A7B4D4119A7C29723FA4A1F90A1AAA78E2AF5AFF3220F093523A35631EAD55B7724D786C23DF1F6A7C4CA3763BAF6F6E34CEACF9C8EA549D34A0D5AD11F323C28642406E284D1D9B73FF123CF63A3A91351A942F223FF34ED282F28D61111344DA344566B5AD
// REVISION: 2.0
// GUID: 1F36F96D-794E-42A8-832A-F5BBBA2B139E
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_WIFI.c
// REVISION: 1.0
// GUID: 1F36F96D-794E-42A8-832A-F5BBBA2B139E
// DATE: 30\11\2026
// DIR: CAL\RE\RE_CAL_WIFI.c
/*********************************************************************
 *                  Flowcode CAL WiFi File
 *
 * File: RE_CAL_WIFI.c
 *
 * (c) 2026 Matrix TSL
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT NOT LIMITED
 * TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. THE COMPANY SHALL NOT,
 * IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL OR
 * CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 * Changelog:
 *
 *  date  | by | description
 * -------+----+-----------------------------------------------------
 * 301126 |    | Created: WLAN (ESP32) component support on the Arduino
 *        |    | UNO R4 WiFi via its ESP32-S3 co-processor
 */

/*
 * The UNO R4 WiFi's ESP32-S3 runs Arduino's "UNO R4 WiFi USB Bridge" firmware,
 * which offers WiFi/TCP as text commands on a UART wired to the RA4M1's SCI1
 * (TXD1 = P501, RXD1 = P502, 115200 8N1). This file implements the same C
 * functions as ESP\ESP_CAL_WIFI.c on top of those commands, so the standard
 * WLAN (ESP32) component - and everything layered on it (NetworkComms, MQTT,
 * Modbus TCP, ...) - works unchanged on the UNO R4 WiFi.
 *
 * Protocol (arduino/uno-r4-wifi-usb-bridge, shared commands.h with WiFiS3):
 *   request   AT+CMD\r\n | AT+CMD?\r\n | AT+CMD=arg,arg\r\n   ('\' escapes , " \)
 *   response  [+CMD: value\r\n] then OK\r\n or ERROR\r\n
 *   sized     +CLIENTRECEIVE: n|<n raw bytes>OK\r\n
 *   send      AT+CLIENTSEND=sock,n\r\n immediately followed by n raw bytes, then OK
 *
 * Same model as the ESP32 version: one client/listening socket plus one
 * accepted connection, non-blocking reads, 1 = success / 0 = failure.
 */

#ifndef RE_CAL_WIFI_C
#define RE_CAL_WIFI_C

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef WIFI_SCANSIZE
	#define WIFI_SCAN_LIST_MAX	WIFI_SCANSIZE
#else
	#define WIFI_SCAN_LIST_MAX	8
#endif

#define RE_WIFI_BAUD			115200UL
#define RE_WIFI_CMD_TIMEOUT		5000UL		// ms, ordinary commands
#define RE_WIFI_SCAN_TIMEOUT	15000UL		// ms
#define RE_WIFI_LINE_MAX		128

// Status values of +GETSTATUS (bridge at_handler.h)
#define RE_WIFI_ST_CONNECTED		3
#define RE_WIFI_ST_CONNECT_FAILED	4

// Same shapes the WLAN (ESP32) component's native code uses
typedef struct
{
	MX_UINT8 ssid[33];
	MX_SINT8 rssi;
	MX_UINT8 authmode;		// already in the component's 0..7 / 0xFF coding
} re_wifi_ap_record_t;

typedef struct
{
	MX_UINT32 addr;			// lwIP layout: first octet in the least significant byte
} re_wifi_ip4_addr_t;

static MX_UINT16 wifi_scan_count = 0;
static re_wifi_ap_record_t wifi_scan_info[WIFI_SCAN_LIST_MAX];
static re_wifi_ip4_addr_t wifi_ip_addr;

static int re_wifi_sock = -1;		// client socket, or the one allocated before listening
static int re_wifi_server = -1;		// listening server index
static int re_wifi_accepted = -1;	// accepted connection (1000 + n)
static MX_UINT8 re_wifi_ready = 0;
static MX_UINT8 re_wifi_softap = 0;		// 1 after CreateAccessPoint, 0 after ConnectToSSID


/* ------------------------------------------------------------------ millisecond time base
   SysTick runs free with a 1 ms period (SystemInit); COUNTFLAG marks each wrap. The wait
   loops below poll it far more often than once per millisecond. */
static MX_UINT32 re_wifi_ms_count = 0;

static MX_UINT32 re_wifi_ms(void)
{
	if (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)
		re_wifi_ms_count++;
	return re_wifi_ms_count;
}

static void re_wifi_delay_ms(MX_UINT32 ms)
{
	MX_UINT32 start = re_wifi_ms();
	while ((re_wifi_ms() - start) < ms) { }
}


/* ------------------------------------------------------------------ SCI1 link to the ESP32-S3 */
static void re_wifi_uart_init(void)
{
	// SCI1 module start (MSTPCRB.MSTPB30)
	RA_MSTP_START(MSTPCRB, 30);

	R_SCI1->SCR = 0U;
	R_SCI1->SMR = 0U;				// async, 8N1, PCLKA / 1
	R_SCI1->SCMR = 0xF2U;
	R_SCI1->SEMR = (MX_UINT8)(R_SCI0_SEMR_BGDM_Msk | R_SCI0_SEMR_ABCS_Msk);	// 8 base clocks per bit
	R_SCI1->BRR = (MX_UINT8)((RA_PCLKA_HZ / (8UL * RE_WIFI_BAUD)) - 1UL);		// 48 MHz: 51 -> 115384 (+0.16 %)
	delay_us(10);

	RA_PinPeripheral(5, 1, RA_PSEL_SCI(1), 0);				// P501 TXD1
	RA_PinPeripheral(5, 2, RA_PSEL_SCI(1), RA_PFS_PCR);		// P502 RXD1, pull-up

	R_SCI1->SCR = (MX_UINT8)(R_SCI0_SCR_TE_Msk | R_SCI0_SCR_RE_Msk);
}

static void re_wifi_putc(MX_UINT8 c)
{
	while ((R_SCI1->SSR & R_SCI0_SSR_TDRE_Msk) == 0U) { }
	R_SCI1->TDR = c;
}

static void re_wifi_write(const void *buf, MX_UINT16 len)
{
	const MX_UINT8 *p = (const MX_UINT8 *)buf;
	while (len--)
		re_wifi_putc(*p++);
}

static void re_wifi_puts(const char *s)
{
	while (*s)
		re_wifi_putc((MX_UINT8)*s++);
}

// Returns 0..255 for a received byte, -1 if nothing arrived before the deadline
static int re_wifi_getc(MX_UINT32 deadline)
{
	MX_UINT8 ssr;
	while (1)
	{
		ssr = R_SCI1->SSR;
		if (ssr & (R_SCI0_SSR_ORER_Msk | R_SCI0_SSR_FER_Msk | R_SCI0_SSR_PER_Msk))
		{
			(void)R_SCI1->RDR;
			R_SCI1->SSR = (MX_UINT8)(ssr & ~(R_SCI0_SSR_ORER_Msk | R_SCI0_SSR_FER_Msk | R_SCI0_SSR_PER_Msk));
		}
		if (ssr & R_SCI0_SSR_RDRF_Msk)
			return R_SCI1->RDR;
		if ((MX_SINT32)(re_wifi_ms() - deadline) >= 0)
			return -1;
	}
}

static void re_wifi_flush_rx(void)
{
	MX_UINT32 deadline = re_wifi_ms() + 2;
	while (re_wifi_getc(deadline) >= 0)
		deadline = re_wifi_ms() + 2;
}


/* ------------------------------------------------------------------ command helpers */

// Append a string argument with the bridge's escaping (\ before , " and \)
static void re_wifi_put_arg(const char *s)
{
	while (*s)
	{
		if ((*s == ',') || (*s == '"') || (*s == '\\'))
			re_wifi_putc('\\');
		re_wifi_putc((MX_UINT8)*s++);
	}
}

static void re_wifi_put_uint(MX_UINT32 v)
{
	char tmp[12];
	sprintf(tmp, "%lu", (unsigned long)v);
	re_wifi_puts(tmp);
}

static void re_wifi_put_int(MX_SINT32 v)
{
	char tmp[12];
	sprintf(tmp, "%ld", (long)v);
	re_wifi_puts(tmp);
}

// Read one line (without CR/LF). Returns length, or -1 on timeout.
static int re_wifi_read_line(char *line, int size, MX_UINT32 deadline)
{
	int n = 0, c;
	while (1)
	{
		c = re_wifi_getc(deadline);
		if (c < 0)
			return -1;
		if (c == '\r')
			continue;
		if (c == '\n')
		{
			line[n] = 0;
			return n;
		}
		if (n < (size - 1))
			line[n++] = (char)c;
	}
}

/*
 * Wait for the end of a response. Copies the value of the first "+CMD: value" line into
 * value (if given). Returns 1 for OK, 0 for ERROR or timeout.
 */
static MX_UINT8 re_wifi_response(char *value, int value_size, MX_UINT32 timeout_ms)
{
	char line[RE_WIFI_LINE_MAX];
	char *colon;
	MX_UINT32 deadline = re_wifi_ms() + timeout_ms;
	MX_UINT8 have_value = 0;

	if (value && value_size)
		value[0] = 0;

	while (re_wifi_read_line(line, sizeof(line), deadline) >= 0)
	{
		if (strcmp(line, "OK") == 0)
			return 1;
		if ((strcmp(line, "ERROR") == 0) || (strncmp(line, "+ERROR", 6) == 0))
			return 0;
		if ((line[0] == '+') && !have_value && (colon = strchr(line, ':')) != 0)
		{
			colon++;
			while (*colon == ' ')
				colon++;
			if (value && value_size)
			{
				strncpy(value, colon, value_size - 1);
				value[value_size - 1] = 0;
			}
			have_value = 1;
		}
	}
	return 0;
}

// Send "AT<cmd>\r\n" (cmd includes the '+') and wait for the response
static MX_UINT8 re_wifi_simple(const char *cmd, char *value, int value_size, MX_UINT32 timeout_ms)
{
	re_wifi_flush_rx();
	re_wifi_puts("AT");
	re_wifi_puts(cmd);
	re_wifi_puts("\r\n");
	return re_wifi_response(value, value_size, timeout_ms);
}

// Command with one integer argument: AT<cmd>=n
static MX_UINT8 re_wifi_cmd_int(const char *cmd, MX_SINT32 n, char *value, int value_size)
{
	re_wifi_flush_rx();
	re_wifi_puts("AT");
	re_wifi_puts(cmd);
	re_wifi_putc('=');
	re_wifi_put_int(n);
	re_wifi_puts("\r\n");
	return re_wifi_response(value, value_size, RE_WIFI_CMD_TIMEOUT);
}

// "a.b.c.d" -> lwIP-style address (first octet in the low byte)
static MX_UINT32 re_wifi_parse_ip(const char *s)
{
	MX_UINT32 addr = 0, octet;
	int i;
	for (i = 0; i < 4; i++)
	{
		octet = (MX_UINT32)strtoul(s, (char **)&s, 10);
		addr |= (octet & 0xFFUL) << (8 * i);
		if (*s == '.')
			s++;
	}
	return addr;
}

static void re_wifi_read_ip(MX_UINT8 softap)
{
	char value[24];
	MX_UINT8 ok;
	if (softap)
		ok = re_wifi_simple("+IPSOFTAP", value, sizeof(value), RE_WIFI_CMD_TIMEOUT);
	else
		ok = re_wifi_cmd_int("+IPSTA", 0, value, sizeof(value));		// 0 = IP_ADDR
	wifi_ip_addr.addr = ok ? re_wifi_parse_ip(value) : 0;
}


/* ------------------------------------------------------------------ WLAN (ESP32) component API */

static MX_UINT8 wifi_initialise(void)
{
	MX_UINT8 tries;
	re_wifi_uart_init();
	re_wifi_sock = re_wifi_server = re_wifi_accepted = -1;
	wifi_scan_count = 0;
	wifi_ip_addr.addr = 0;

	// The bridge may still be booting after power-up: retry like Arduino's ModemClass::begin
	for (tries = 0; tries < 10; tries++)
	{
		if (re_wifi_simple("+SOFTRESETWIFI", 0, 0, 500))
		{
			re_wifi_ready = 1;
			return 1;
		}
	}
	re_wifi_ready = 0;
	return 0;
}

static MX_UINT8 wifi_uninitialise(void)
{
	re_wifi_simple("+SOFTRESETWIFI", 0, 0, RE_WIFI_CMD_TIMEOUT);
	re_wifi_ready = 0;
	return 1;
}

static MX_UINT8 wifi_connect_to_ssid(MX_STRING ssid, MX_STRING password, MX_UINT8 timeout)
{
	char value[16];
	MX_UINT32 start;

	if (timeout == 0)
		timeout = 20;		// same default as the ESP32 version
	wifi_ip_addr.addr = 0;

	re_wifi_cmd_int("+MODE", 1, 0, 0);		// station
	re_wifi_softap = 0;

	re_wifi_flush_rx();
	re_wifi_puts("AT+BEGINSTA=");
	re_wifi_put_arg((const char *)ssid);
	if (password && password[0])
	{
		re_wifi_putc(',');
		re_wifi_put_arg((const char *)password);
	}
	re_wifi_puts("\r\n");
	if (!re_wifi_response(value, sizeof(value), RE_WIFI_CMD_TIMEOUT))
		return 0;

	/* The bridge reports "connected" as soon as the station associates
	   (ARDUINO_EVENT_WIFI_STA_CONNECTED), before DHCP has given it an address.
	   Like the ESP32 version, only report success once there is an IP. */
	start = re_wifi_ms();
	while ((re_wifi_ms() - start) < ((MX_UINT32)timeout * 1000UL))
	{
		if (re_wifi_simple("+GETSTATUS?", value, sizeof(value), RE_WIFI_CMD_TIMEOUT)
			&& (atoi(value) == RE_WIFI_ST_CONNECTED))
		{
			re_wifi_read_ip(0);
			if (wifi_ip_addr.addr != 0)
				return 1;
		}
		re_wifi_delay_ms(250);
	}
	return 0;
}

static MX_UINT8 wifi_disconnect()
{
	return re_wifi_simple("+DISCONNECT", 0, 0, RE_WIFI_CMD_TIMEOUT);
}

static MX_UINT8 wifi_create_softap(MX_STRING ssid, MX_STRING password, MX_UINT8 mode)
{
	char value[8];
	(void)mode;		// the bridge chooses open / WPA2 from whether a password is given

	re_wifi_cmd_int("+MODE", 2, 0, 0);		// access point
	re_wifi_softap = 1;

	re_wifi_flush_rx();
	re_wifi_puts("AT+BEGINSOFTAP=");
	re_wifi_put_arg((const char *)ssid);
	re_wifi_putc(',');
	if (password)
		re_wifi_put_arg((const char *)password);
	re_wifi_puts(",1\r\n");				// channel 1, as the ESP32 version's default
	if (!re_wifi_response(value, sizeof(value), RE_WIFI_CMD_TIMEOUT) || (atoi(value) == 0))
		return 0;

	re_wifi_read_ip(1);
	return 1;
}

// "WPA2" etc. -> the WLAN (ESP32) component's coding
static MX_UINT8 re_wifi_auth_code(const char *s)
{
	if (strcmp(s, "open") == 0)			return 0;
	if (strcmp(s, "WEP") == 0)			return 1;
	if (strcmp(s, "WPA") == 0)			return 2;
	if (strcmp(s, "WPA2") == 0)			return 3;
	if (strcmp(s, "WPA+WPA2") == 0)		return 4;
	if (strcmp(s, "WPA2-EAP") == 0)		return 5;
	if (strcmp(s, "WPA3") == 0)			return 6;
	if (strcmp(s, "WPA2+WPA3") == 0)	return 7;
	return 0xFF;
}

/*
 * One scan line: "SSID | aa:bb:cc:dd:ee:ff | -52 | 6 | WPA2" (the first one follows the
 * "+WIFISCAN: " prompt). Parsed from the right so an SSID containing " | " still works.
 */
static void re_wifi_scan_line(char *line)
{
	char *field[5];
	char *p;
	int i;
	re_wifi_ap_record_t *ap;

	if (strncmp(line, "+WIFISCAN:", 10) == 0)
	{
		// first line: "+WIFISCAN: <total length>|<first result>"
		line += 10;
		while (*line == ' ')
			line++;
		while ((*line >= '0') && (*line <= '9'))
			line++;
		if (*line == '|')
			line++;
	}
	if (!line[0] || (wifi_scan_count >= WIFI_SCAN_LIST_MAX))
		return;

	for (i = 4; i > 0; i--)
	{
		p = strstr(line, " | ");
		if (!p) return;
		// find the last separator
		while (strstr(p + 3, " | ")) p = strstr(p + 3, " | ");
		*p = 0;
		field[i] = p + 3;
	}
	field[0] = line;

	ap = &wifi_scan_info[wifi_scan_count++];
	strncpy((char *)ap->ssid, field[0], sizeof(ap->ssid) - 1);
	ap->ssid[sizeof(ap->ssid) - 1] = 0;
	ap->rssi = (MX_SINT8)atoi(field[2]);
	ap->authmode = re_wifi_auth_code(field[4]);
}

static MX_UINT16 wifi_scan(void)
{
	char line[RE_WIFI_LINE_MAX];
	MX_UINT32 deadline;

	wifi_scan_count = 0;
	memset(wifi_scan_info, 0, sizeof(wifi_scan_info));

	re_wifi_cmd_int("+MODE", 1, 0, 0);

	re_wifi_flush_rx();
	re_wifi_puts("AT+WIFISCAN\r\n");
	deadline = re_wifi_ms() + RE_WIFI_SCAN_TIMEOUT;
	while (re_wifi_read_line(line, sizeof(line), deadline) >= 0)
	{
		if (strcmp(line, "OK") == 0)
			return wifi_scan_count;
		if (strcmp(line, "ERROR") == 0)
			break;
		re_wifi_scan_line(line);
	}
	return wifi_scan_count;
}

static MX_SINT8 wifi_scan_rssi(MX_UINT16 index)
{
	return (index < wifi_scan_count) ? wifi_scan_info[index].rssi : 0;
}

static MX_UINT8 wifi_scan_authmode(MX_UINT16 index)
{
	return (index < wifi_scan_count) ? wifi_scan_info[index].authmode : 0xFF;
}

static void* wifi_scan_ssid(MX_UINT16 index)
{
	return (index < wifi_scan_count) ? wifi_scan_info[index].ssid : 0;
}


/* ------------------------------------------------------------------ sockets */

static void wifi_accept_close(void)
{
	if (re_wifi_accepted >= 0)
		re_wifi_cmd_int("+CLIENTCLOSE", re_wifi_accepted, 0, 0);
	re_wifi_accepted = -1;
}

static void wifi_socket_close(void)
{
	wifi_accept_close();
	if (re_wifi_server >= 0)
		re_wifi_cmd_int("+SERVEREND", re_wifi_server, 0, 0);
	if (re_wifi_sock >= 0)
		re_wifi_cmd_int("+CLIENTCLOSE", re_wifi_sock, 0, 0);
	re_wifi_server = -1;
	re_wifi_sock = -1;
}

static int wifi_socket_open(void)
{
	char value[8];
	wifi_socket_close();
	if (re_wifi_simple("+BEGINCLIENT", value, sizeof(value), RE_WIFI_CMD_TIMEOUT))
	{
		re_wifi_sock = atoi(value);
		return 1;
	}
	return 0;
}

static MX_UINT8 wifi_socket_connect(MX_STRING url, MX_UINT16 urlLen, MX_UINT16 port)
{
	(void)urlLen;
	if (re_wifi_sock < 0)
		return 0;
	re_wifi_flush_rx();
	re_wifi_puts("AT+CLIENTCONNECTNAME=");
	re_wifi_put_int(re_wifi_sock);
	re_wifi_putc(',');
	re_wifi_put_arg((const char *)url);
	re_wifi_putc(',');
	re_wifi_put_uint(port);
	re_wifi_puts("\r\n");
	return re_wifi_response(0, 0, 20000UL);		// DNS + TCP connect
}

static int re_wifi_active_socket(void)
{
	return (re_wifi_accepted >= 0) ? re_wifi_accepted : re_wifi_sock;
}

// Non-blocking: returns the bytes available now (up to size), 0 if none
static MX_UINT16 wifi_socket_read(void* buffer, MX_UINT16 bufferLen, MX_UINT16 size)
{
	char head[24];
	MX_UINT8 *out = (MX_UINT8 *)buffer;
	MX_UINT32 deadline;
	int sock = re_wifi_active_socket();
	int c, n = 0, i, total;

	if ((sock < 0) || (size == 0))
		return 0;
	if (bufferLen && (size > bufferLen))
		size = bufferLen;

	re_wifi_flush_rx();
	re_wifi_puts("AT+CLIENTRECEIVE=");
	re_wifi_put_int(sock);
	re_wifi_putc(',');
	re_wifi_put_uint(size);
	re_wifi_puts("\r\n");

	// "+CLIENTRECEIVE: <n>|" or "ERROR"
	deadline = re_wifi_ms() + RE_WIFI_CMD_TIMEOUT;
	i = 0;
	while (1)
	{
		c = re_wifi_getc(deadline);
		if (c < 0)
			return 0;
		if (c == '|')
			break;
		if (c == '\n')
		{
			head[i] = 0;
			if (strstr(head, "ERROR"))
				return 0;
			i = 0;
			continue;
		}
		if ((c != '\r') && (i < (int)sizeof(head) - 1))
			head[i++] = (char)c;
	}
	head[i] = 0;
	total = atoi(strchr(head, ':') ? strchr(head, ':') + 1 : head);

	for (i = 0; i < total; i++)
	{
		c = re_wifi_getc(deadline);
		if (c < 0)
			break;
		if (n < size)
			out[n++] = (MX_UINT8)c;
	}
	re_wifi_response(0, 0, RE_WIFI_CMD_TIMEOUT);		// trailing OK
	return (MX_UINT16)n;
}

static MX_UINT16 wifi_socket_write(void* buffer, MX_UINT16 bufferLen, MX_UINT16 size)
{
	int sock = re_wifi_active_socket();
	(void)bufferLen;

	if ((sock < 0) || (size == 0))
		return 0;
	re_wifi_flush_rx();
	re_wifi_puts("AT+CLIENTSEND=");
	re_wifi_put_int(sock);
	re_wifi_putc(',');
	re_wifi_put_uint(size);
	re_wifi_puts("\r\n");
	re_wifi_write(buffer, size);
	return re_wifi_response(0, 0, RE_WIFI_CMD_TIMEOUT) ? size : 0;
}

static MX_UINT8 wifi_socket_listen(MX_UINT16 port)
{
	char value[8];
	// The bridge's server is separate from the client allocated by wifi_socket_open
	if (re_wifi_sock >= 0)
		re_wifi_cmd_int("+CLIENTCLOSE", re_wifi_sock, 0, 0);
	re_wifi_sock = -1;
	if (re_wifi_cmd_int("+BEGINSERVER", port, value, sizeof(value)))
	{
		re_wifi_server = atoi(value);
		return 1;
	}
	return 0;
}

// Non-blocking: 1 if a client connection was accepted
static MX_UINT8 wifi_accept_open(void)
{
	char value[8];
	int sock;
	if (re_wifi_server < 0)
		return 0;
	if (re_wifi_cmd_int("+SERVERACCEPT", re_wifi_server, value, sizeof(value)))
	{
		sock = atoi(value);
		if (sock >= 0)
		{
			re_wifi_accepted = sock;
			return 1;
		}
	}
	re_wifi_accepted = -1;
	return 0;
}


/* ------------------------------------------------------------------ network information (also in ESP_CAL_WIFI.c) */

// MAC address of the active interface (station, or access point after CreateAccessPoint)
static MX_UINT8 wifi_get_mac(MX_UINT8 *mac)
{
	char value[24];
	const char *p = value;
	MX_UINT8 i;

	if (!re_wifi_simple(re_wifi_softap ? "+MACSOFTAP?" : "+MACSTA?", value, sizeof(value), RE_WIFI_CMD_TIMEOUT)
		|| (strlen(value) < 17))
	{
		memset(mac, 0, 6);
		return 0;
	}
	for (i = 0; i < 6; i++)
	{
		mac[i] = (MX_UINT8)strtoul(p, (char **)&p, 16);
		if (*p == ':')
			p++;
	}
	return 1;
}

// Signal strength of the access point we are connected to, in dBm (0 if not connected)
static MX_SINT8 wifi_get_rssi(void)
{
	char value[8];
	if (re_wifi_simple("+GETRSSI?", value, sizeof(value), RE_WIFI_CMD_TIMEOUT))
		return (MX_SINT8)atoi(value);
	return 0;
}

// DNS lookup: ip[0] = first octet. Returns 1 if the name was found.
static MX_UINT8 wifi_lookup_host(MX_STRING name, MX_UINT8 *ip)
{
	char value[24];
	MX_UINT32 addr;

	re_wifi_flush_rx();
	re_wifi_puts("AT+HOSTBYNAME=");
	re_wifi_put_arg((const char *)name);
	re_wifi_puts("\r\n");
	if (re_wifi_response(value, sizeof(value), 10000UL) && value[0])
	{
		addr = re_wifi_parse_ip(value);
		ip[0] = (MX_UINT8)addr;
		ip[1] = (MX_UINT8)(addr >> 8);
		ip[2] = (MX_UINT8)(addr >> 16);
		ip[3] = (MX_UINT8)(addr >> 24);
		return 1;
	}
	memset(ip, 0, 4);
	return 0;
}

/* Ping a host name or IP address 'count' times.
   Returns the average round trip in ms (>= 0), or -2 no reply, -3 name not found, -4 error. */
static MX_SINT16 wifi_ping(MX_STRING host, MX_UINT8 count)
{
	char value[12];

	if (count == 0)
		count = 1;
	re_wifi_flush_rx();
	re_wifi_puts("AT+PING=,");					// first argument is unused by the bridge
	re_wifi_put_arg((const char *)host);
	re_wifi_puts(",64,");						// TTL
	re_wifi_put_uint(count);
	re_wifi_puts("\r\n");
	if (re_wifi_response(value, sizeof(value), ((MX_UINT32)count * 2000UL) + RE_WIFI_CMD_TIMEOUT) && value[0])
		return (MX_SINT16)atoi(value);
	return -4;
}

/* Network time. The ESP32-S3 keeps its own clock in step with pool.ntp.org once it is
   connected; copy it into the C library clock (RE_CAL_TIME.c) so time() etc. follow it.
   Tries 'retries' times, 2 s apart (the first sync takes a moment after connecting). */
static MX_UINT8 wifi_time_sync(MX_UINT16 retries)
{
	char value[16];
	struct timeval tv;
	MX_UINT32 epoch;

	if (retries == 0)
		retries = 1;
	while (retries--)
	{
		if (re_wifi_simple("+GETTIME=", value, sizeof(value), RE_WIFI_CMD_TIMEOUT))
		{
			epoch = (MX_UINT32)strtoul(value, 0, 10);
			if (epoch)
			{
				tv.tv_sec = (time_t)epoch;
				tv.tv_usec = 0;
				settimeofday(&tv, 0);
				return 1;
			}
		}
		if (retries)
			re_wifi_delay_ms(2000);
	}
	return 0;
}

#endif	/* RE_CAL_WIFI_C */

