// CRC: 675B15CA0DE03A7497A65F03351863B93D8DFBB3B6960DACF67DB601F837E3BE1D86217133B85B8A1CA403D097B6B694DD04A5F8AD9BEEB1823278EF8F2BA19C959E45E6CA30B9E43CF693D0E7996D2F40F95D75065804C8A9B11F738DF98E15D0C52DE88148C0C6E0BC4948E4A18C11710BEC109455A350E94F3C3DD9B695B8CA7488BB66E571942979CF4FDA9741E4B69E88E87A6DB2555294896C956AC263324F3E022CC7E49C3A26EC31064C195D7DE27EDF0A275890549D34A0D5AD11F3646E992AC304C1CE6C2119DE4B526DB875C2C31CB7CB9057EC7A7697432197DD7C4D788F9A5608EF
// REVISION: 4.0
// GUID: BF84D661-232A-497D-838D-80DE82FE5ACD
// DATE: 08\12\2026
// DIR: CAL\STARM\STARM_CAL_WIFI.c
/*********************************************************************
 *                  Flowcode CAL WiFi File
 *
 * File: STARM_CAL_WIFI.c
 *
 * (c) 2026 Matrix TSL
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * Company) for its Flowcode graphical programming language is
 * intended and supplied to you, the Companys customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN AS IS CONDITION. NO WARRANTIES,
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
 * 071226 |    | Created: WLAN (ESP32) component support on STM32H7 boards
 *        |    | with a CYW4343W radio on SDMMC1 (Arduino Giga R1 WiFi)
 */

/*
 * Same C functions as ESP\ESP_CAL_WIFI.c, so the standard WLAN (ESP32) component and
 * everything layered on it work unchanged. Built on:
 *   Compiler\STARM\whd   Infineon Wi-Fi Host Driver 1.94 + bare metal STM32H7 port
 *   Compiler\STARM\lwip  lwIP 2.2.1 (IPv4, NO_SYS) - raw TCP API
 * Same model as the ESP32 version: one client/listening socket plus one accepted
 * connection, non-blocking reads, 1 = success / 0 = failure.
 *
 * The radio and TCP/IP stack run on this core and are serviced whenever a WiFi function
 * is called (and while they wait), so call the component (e.g. a socket read) regularly.
 */

#ifndef STARM_CAL_WIFI_C
#define STARM_CAL_WIFI_C

#if !defined(STM32H7)
	#error "The WLAN component on STM32 needs an STM32H7 with a CYW4343W radio (Arduino Giga R1 WiFi)"
#endif

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "whd_all.c"
#include "lwip/tcp.h"
#include "lwip/raw.h"
#include "lwip/dns.h"
#include "lwip/icmp.h"
#include "lwip/inet_chksum.h"
#include "lwip/ip4.h"

#ifdef WIFI_SCANSIZE
	#define WIFI_SCAN_LIST_MAX	WIFI_SCANSIZE
#else
	#define WIFI_SCAN_LIST_MAX	8
#endif

#define STW_CMD_TIMEOUT		5000UL		// ms, socket writes
#define STW_CONNECT_TIMEOUT	20000UL		// ms, DNS + TCP connect
#define STW_DNS_TIMEOUT		10000UL		// ms

// Same shapes the WLAN (ESP32) component's native code uses
typedef struct
{
	MX_UINT8 ssid[33];
	MX_SINT8 rssi;
	MX_UINT8 authmode;		// the component's 0..7 / 0xFF coding
} stw_ap_record_t;

typedef struct
{
	MX_UINT32 addr;			// lwIP layout: first octet in the least significant byte
} stw_ip4_addr_t;

static MX_UINT16 wifi_scan_count = 0;
static stw_ap_record_t wifi_scan_info[WIFI_SCAN_LIST_MAX];
static stw_ip4_addr_t wifi_ip_addr;

/* A TCP connection: lwIP pcb, received data not yet read, state */
#define STW_ST_NONE			0
#define STW_ST_CONNECTING	1
#define STW_ST_CONNECTED	2
#define STW_ST_CLOSED		3		// closed by the peer or failed (unread data may remain)

typedef struct
{
	struct tcp_pcb *pcb;
	struct pbuf *rx;
	volatile MX_UINT8 state;
} stw_conn_t;

static stw_conn_t stw_client;		// client connection
static stw_conn_t stw_accepted;		// connection taken by wifi_accept_open
static stw_conn_t stw_pending;		// incoming connection waiting for wifi_accept_open
static struct tcp_pcb *stw_listen_pcb;
static MX_UINT8 stw_ready = 0;		// radio on
static MX_UINT8 stw_joined = 0;


/* ------------------------------------------------------------------ helpers */

static void stw_service(void)
{
	whd_bm_net_poll();
}

static void stw_wait_ms(MX_UINT32 ms)
{
	MX_UINT32 start = HAL_GetTick();
	do
	{
		stw_service();
	} while ((HAL_GetTick() - start) < ms);
}

static err_t stw_recv_cb(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err)
{
	stw_conn_t *c = (stw_conn_t *)arg;
	(void)pcb; (void)err;

	if (c == NULL)
	{
		if (p)
			pbuf_free(p);
		return ERR_OK;
	}
	if (p == NULL)
	{
		c->state = STW_ST_CLOSED;		// peer closed: keep any unread data
		return ERR_OK;
	}
	if (c->rx == NULL)
		c->rx = p;
	else
		pbuf_cat(c->rx, p);
	return ERR_OK;
}

static void stw_err_cb(void *arg, err_t err)
{
	stw_conn_t *c = (stw_conn_t *)arg;
	(void)err;
	if (c != NULL)
	{
		c->pcb = NULL;					// lwIP has already freed it
		c->state = STW_ST_CLOSED;
	}
}

static void stw_attach(stw_conn_t *c, struct tcp_pcb *pcb)
{
	c->pcb = pcb;
	tcp_arg(pcb, c);
	tcp_recv(pcb, stw_recv_cb);
	tcp_err(pcb, stw_err_cb);
}

static void stw_conn_close(stw_conn_t *c)
{
	if (c->pcb != NULL)
	{
		tcp_arg(c->pcb, NULL);
		tcp_recv(c->pcb, NULL);
		tcp_err(c->pcb, NULL);
		if (tcp_close(c->pcb) != ERR_OK)
			tcp_abort(c->pcb);
		c->pcb = NULL;
	}
	if (c->rx != NULL)
	{
		pbuf_free(c->rx);
		c->rx = NULL;
	}
	c->state = STW_ST_NONE;
}

/* Host name or dotted address -> IP. 1 = found */
static volatile MX_UINT8 stw_dns_done;
static ip_addr_t stw_dns_addr;

static void stw_dns_cb(const char *name, const ip_addr_t *ipaddr, void *arg)
{
	(void)name; (void)arg;
	if (ipaddr != NULL)
	{
		ip_addr_copy(stw_dns_addr, *ipaddr);
		stw_dns_done = 1;
	}
	else
	{
		stw_dns_done = 2;
	}
}

static MX_UINT8 stw_resolve(const char *name, ip_addr_t *addr)
{
	MX_UINT32 start;
	err_t e;

	if (ipaddr_aton(name, addr))
		return 1;
	if (!stw_joined)
		return 0;
	stw_dns_done = 0;
	e = dns_gethostbyname(name, &stw_dns_addr, stw_dns_cb, NULL);
	if (e == ERR_OK)
	{
		ip_addr_copy(*addr, stw_dns_addr);
		return 1;
	}
	if (e != ERR_INPROGRESS)
		return 0;
	start = HAL_GetTick();
	while ((stw_dns_done == 0) && ((HAL_GetTick() - start) < STW_DNS_TIMEOUT))
		stw_service();
	if (stw_dns_done == 1)
	{
		ip_addr_copy(*addr, stw_dns_addr);
		return 1;
	}
	return 0;
}

// WHD security flags -> the WLAN (ESP32) component's coding
static MX_UINT8 stw_auth_code(MX_UINT32 sec)
{
	if (sec == WHD_SECURITY_OPEN)						return 0;
	if (sec & ENTERPRISE_ENABLED)						return 5;
	if ((sec & WPA3_SECURITY) && (sec & WPA2_SECURITY))	return 7;
	if (sec & WPA3_SECURITY)							return 6;
	if ((sec & WPA2_SECURITY) && (sec & WPA_SECURITY))	return 4;
	if (sec & WPA2_SECURITY)							return 3;
	if (sec & WPA_SECURITY)								return 2;
	if (sec & WEP_ENABLED)								return 1;
	return 0xFF;
}


/* ------------------------------------------------------------------ radio and network */

static MX_UINT8 wifi_initialise(void)
{
	wifi_scan_count = 0;
	wifi_ip_addr.addr = 0;
	if (!stw_ready)
	{
		if (whd_bm_wifi_on() != 0)
			return 0;
		stw_ready = 1;
	}
	return 1;
}

static void wifi_socket_close(void);

static MX_UINT8 wifi_disconnect()
{
	wifi_socket_close();
	whd_bm_net_stop();
	if (stw_joined && (whd_bm_ifp != NULL))
		whd_wifi_leave(whd_bm_ifp);
	stw_joined = 0;
	wifi_ip_addr.addr = 0;
	return 1;
}

static MX_UINT8 wifi_uninitialise(void)
{
	wifi_disconnect();
	return 1;
}

static MX_UINT8 wifi_connect_to_ssid(MX_STRING ssid, MX_STRING password, MX_UINT8 timeout)
{
	static whd_sync_scan_result_t aps[16];
	whd_ssid_t s;
	whd_security_t sec;
	MX_UINT32 n, i, start;
	MX_UINT8 keylen;

	if (!stw_ready && !wifi_initialise())
		return 0;
	if (stw_joined)
		wifi_disconnect();
	if (timeout == 0)
		timeout = 20;		// same default as the ESP32 version

	s.length = (uint8_t)strlen((const char *)ssid);
	if (s.length > 32)
		s.length = 32;
	memcpy(s.value, ssid, s.length);
	keylen = (password != NULL) ? (MX_UINT8)strlen((const char *)password) : 0;

	// The join needs the network's security type: take it from a scan
	sec = (keylen != 0) ? WHD_SECURITY_WPA2_AES_PSK : WHD_SECURITY_OPEN;
	n = whd_wifi_scan_synch(whd_bm_ifp, aps, 16);
	for (i = 0; (i < n) && (i < 16); i++)
	{
		if ((aps[i].SSID.length == s.length) && (memcmp(aps[i].SSID.value, s.value, s.length) == 0))
		{
			sec = aps[i].security;
			break;
		}
	}
	if (whd_wifi_join(whd_bm_ifp, &s, sec, (const uint8_t *)password, keylen) != WHD_SUCCESS)
		return 0;
	stw_joined = 1;

	// Like the ESP32 version, only report success once DHCP has given us an address
	whd_bm_net_start(NULL, 0, 0, 0);
	start = HAL_GetTick();
	while ((HAL_GetTick() - start) < ((MX_UINT32)timeout * 1000UL))
	{
		stw_service();
		wifi_ip_addr.addr = whd_bm_net_ip();
		if (wifi_ip_addr.addr != 0)
			return 1;
	}
	return 0;
}

static MX_UINT8 wifi_create_softap(MX_STRING ssid, MX_STRING password, MX_UINT8 mode)
{
	(void)ssid; (void)password; (void)mode;
	return 0;		// access point mode is not supported on this target yet
}

static MX_UINT16 wifi_scan(void)
{
	static whd_sync_scan_result_t aps[WIFI_SCAN_LIST_MAX];
	MX_UINT32 n, i, l;

	wifi_scan_count = 0;
	memset(wifi_scan_info, 0, sizeof(wifi_scan_info));
	if (!stw_ready && !wifi_initialise())
		return 0;

	n = whd_wifi_scan_synch(whd_bm_ifp, aps, WIFI_SCAN_LIST_MAX);
	for (i = 0; (i < n) && (i < WIFI_SCAN_LIST_MAX); i++)
	{
		l = (aps[i].SSID.length > 32) ? 32 : aps[i].SSID.length;
		memcpy(wifi_scan_info[i].ssid, aps[i].SSID.value, l);
		wifi_scan_info[i].ssid[l] = 0;
		wifi_scan_info[i].rssi = (MX_SINT8)aps[i].signal_strength;
		wifi_scan_info[i].authmode = stw_auth_code(aps[i].security);
	}
	wifi_scan_count = (MX_UINT16)i;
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
	stw_conn_close(&stw_accepted);
}

static void wifi_socket_close(void)
{
	stw_conn_close(&stw_accepted);
	stw_conn_close(&stw_pending);
	stw_conn_close(&stw_client);
	if (stw_listen_pcb != NULL)
	{
		tcp_arg(stw_listen_pcb, NULL);
		tcp_close(stw_listen_pcb);
		stw_listen_pcb = NULL;
	}
}

static int wifi_socket_open(void)
{
	wifi_socket_close();
	return (stw_joined) ? 1 : 0;
}

static err_t stw_connected_cb(void *arg, struct tcp_pcb *pcb, err_t err)
{
	stw_conn_t *c = (stw_conn_t *)arg;
	(void)pcb;
	if (c != NULL)
		c->state = (err == ERR_OK) ? STW_ST_CONNECTED : STW_ST_CLOSED;
	return ERR_OK;
}

static MX_UINT8 wifi_socket_connect(MX_STRING url, MX_UINT16 urlLen, MX_UINT16 port)
{
	ip_addr_t addr;
	struct tcp_pcb *pcb;
	MX_UINT32 start;
	(void)urlLen;

	stw_conn_close(&stw_client);
	if (!stw_joined || !stw_resolve((const char *)url, &addr))
		return 0;
	pcb = tcp_new_ip_type(IPADDR_TYPE_V4);
	if (pcb == NULL)
		return 0;
	stw_attach(&stw_client, pcb);
	stw_client.state = STW_ST_CONNECTING;
	if (tcp_connect(pcb, &addr, port, stw_connected_cb) != ERR_OK)
	{
		stw_conn_close(&stw_client);
		return 0;
	}
	start = HAL_GetTick();
	while ((stw_client.state == STW_ST_CONNECTING) && ((HAL_GetTick() - start) < STW_CONNECT_TIMEOUT))
		stw_service();
	if (stw_client.state == STW_ST_CONNECTED)
		return 1;
	stw_conn_close(&stw_client);
	return 0;
}

static stw_conn_t *stw_active(void)
{
	return (stw_accepted.state != STW_ST_NONE) ? &stw_accepted : &stw_client;
}

// Non-blocking: returns the bytes available now (up to size), 0 if none
static MX_UINT16 wifi_socket_read(void* buffer, MX_UINT16 bufferLen, MX_UINT16 size)
{
	stw_conn_t *c;
	MX_UINT16 n = 0, copied;

	stw_service();
	c = stw_active();
	if ((c->rx == NULL) || (size == 0))
		return 0;
	if (bufferLen && (size > bufferLen))
		size = bufferLen;

	while ((c->rx != NULL) && (n < size))
	{
		copied = pbuf_copy_partial(c->rx, (MX_UINT8 *)buffer + n, (u16_t)(size - n), 0);
		if (copied == 0)
			break;
		n += copied;
		c->rx = pbuf_free_header(c->rx, copied);
	}
	if ((c->pcb != NULL) && (n != 0))
		tcp_recved(c->pcb, n);
	return n;
}

static MX_UINT16 wifi_socket_write(void* buffer, MX_UINT16 bufferLen, MX_UINT16 size)
{
	stw_conn_t *c = stw_active();
	const MX_UINT8 *data = (const MX_UINT8 *)buffer;
	MX_UINT16 sent = 0, len;
	MX_UINT32 start = HAL_GetTick();
	(void)bufferLen;

	while (sent < size)
	{
		if ((c->pcb == NULL) || (c->state != STW_ST_CONNECTED))
			break;
		len = tcp_sndbuf(c->pcb);
		if (len > (size - sent))
			len = size - sent;
		if ((len != 0) && (tcp_write(c->pcb, data + sent, len, TCP_WRITE_FLAG_COPY) == ERR_OK))
		{
			sent += len;
			tcp_output(c->pcb);
			start = HAL_GetTick();
		}
		else
		{
			if ((HAL_GetTick() - start) >= STW_CMD_TIMEOUT)
				break;
			stw_service();		// wait for acknowledgements to free send buffer
		}
	}
	if ((c->pcb != NULL) && (sent != 0))
		tcp_output(c->pcb);
	stw_service();
	return sent;
}

static err_t stw_accept_cb(void *arg, struct tcp_pcb *newpcb, err_t err)
{
	(void)arg;
	if ((err != ERR_OK) || (newpcb == NULL))
		return ERR_VAL;
	if (stw_pending.state != STW_ST_NONE)
	{
		tcp_abort(newpcb);				// one waiting connection at a time
		return ERR_ABRT;
	}
	stw_attach(&stw_pending, newpcb);
	stw_pending.state = STW_ST_CONNECTED;
	return ERR_OK;
}

static MX_UINT8 wifi_socket_listen(MX_UINT16 port)
{
	struct tcp_pcb *pcb;

	stw_conn_close(&stw_client);
	if (stw_listen_pcb != NULL)
	{
		tcp_close(stw_listen_pcb);
		stw_listen_pcb = NULL;
	}
	if (!stw_joined)
		return 0;
	pcb = tcp_new_ip_type(IPADDR_TYPE_V4);
	if (pcb == NULL)
		return 0;
	ip_set_option(pcb, SOF_REUSEADDR);
	if (tcp_bind(pcb, IP_ANY_TYPE, port) != ERR_OK)
	{
		tcp_abort(pcb);
		return 0;
	}
	stw_listen_pcb = tcp_listen(pcb);
	if (stw_listen_pcb == NULL)
		return 0;
	tcp_accept(stw_listen_pcb, stw_accept_cb);
	return 1;
}

// Non-blocking: 1 if a client connection was accepted
static MX_UINT8 wifi_accept_open(void)
{
	stw_service();
	if (stw_pending.state == STW_ST_NONE)
		return 0;
	stw_conn_close(&stw_accepted);
	stw_accepted = stw_pending;
	if (stw_accepted.pcb != NULL)
		tcp_arg(stw_accepted.pcb, &stw_accepted);
	stw_pending.pcb = NULL;
	stw_pending.rx = NULL;
	stw_pending.state = STW_ST_NONE;
	return 1;
}


/* ------------------------------------------------------------------ network information */

// MAC address of the station interface
static MX_UINT8 wifi_get_mac(MX_UINT8 *mac)
{
	whd_mac_t m;
	if (stw_ready && (whd_wifi_get_mac_address(whd_bm_ifp, &m) == WHD_SUCCESS))
	{
		memcpy(mac, m.octet, 6);
		return 1;
	}
	memset(mac, 0, 6);
	return 0;
}

// Signal strength of the access point we are connected to, in dBm (0 if not connected)
static MX_SINT8 wifi_get_rssi(void)
{
	int32_t rssi = 0;
	if (stw_joined && (whd_wifi_get_rssi(whd_bm_ifp, &rssi) == WHD_SUCCESS))
		return (MX_SINT8)rssi;
	return 0;
}

// DNS lookup: ip[0] = first octet. Returns 1 if the name was found.
static MX_UINT8 wifi_lookup_host(MX_STRING name, MX_UINT8 *ip)
{
	ip_addr_t addr;
	MX_UINT32 a;

	if (stw_resolve((const char *)name, &addr))
	{
		a = ip4_addr_get_u32(ip_2_ip4(&addr));
		ip[0] = (MX_UINT8)a;
		ip[1] = (MX_UINT8)(a >> 8);
		ip[2] = (MX_UINT8)(a >> 16);
		ip[3] = (MX_UINT8)(a >> 24);
		return 1;
	}
	memset(ip, 0, 4);
	return 0;
}

/* Ping: ICMP echo on a raw pcb */
#define STW_PING_ID			0xFC01
#define STW_PING_DATA		32
static volatile MX_UINT8 stw_ping_got;
static MX_UINT16 stw_ping_seq;

static u8_t stw_ping_recv(void *arg, struct raw_pcb *pcb, struct pbuf *p, const ip_addr_t *addr)
{
	struct icmp_echo_hdr echo;
	MX_UINT16 hlen;
	(void)arg; (void)pcb; (void)addr;

	if (p->tot_len < 20 + sizeof(echo))
		return 0;
	hlen = (MX_UINT16)((*(MX_UINT8 *)p->payload & 0x0F) * 4);		// IPv4 header length
	if (pbuf_copy_partial(p, &echo, sizeof(echo), hlen) != sizeof(echo))
		return 0;
	if ((echo.type == ICMP_ER) && (echo.id == PP_HTONS(STW_PING_ID)) && (echo.seqno == lwip_htons(stw_ping_seq)))
	{
		stw_ping_got = 1;
		pbuf_free(p);
		return 1;		// eaten
	}
	return 0;
}

/* Ping a host name or IP address 'count' times.
   Returns the average round trip in ms (>= 0), or -2 no reply, -3 name not found, -4 error. */
static MX_SINT16 wifi_ping(MX_STRING host, MX_UINT8 count)
{
	ip_addr_t addr;
	struct raw_pcb *pcb;
	struct pbuf *p;
	struct icmp_echo_hdr *echo;
	MX_UINT32 start, total = 0;
	MX_UINT8 i, j, replies = 0;

	if (!stw_joined)
		return -4;
	if (!stw_resolve((const char *)host, &addr))
		return -3;
	if (count == 0)
		count = 1;
	pcb = raw_new(IP_PROTO_ICMP);
	if (pcb == NULL)
		return -4;
	raw_recv(pcb, stw_ping_recv, NULL);
	raw_bind(pcb, IP_ADDR_ANY);

	for (i = 0; i < count; i++)
	{
		p = pbuf_alloc(PBUF_IP, sizeof(struct icmp_echo_hdr) + STW_PING_DATA, PBUF_RAM);
		if (p == NULL)
			break;
		echo = (struct icmp_echo_hdr *)p->payload;
		ICMPH_TYPE_SET(echo, ICMP_ECHO);
		ICMPH_CODE_SET(echo, 0);
		echo->id = PP_HTONS(STW_PING_ID);
		echo->seqno = lwip_htons(++stw_ping_seq);
		for (j = 0; j < STW_PING_DATA; j++)
			((MX_UINT8 *)p->payload)[sizeof(struct icmp_echo_hdr) + j] = (MX_UINT8)('a' + (j % 26));
		echo->chksum = 0;
		echo->chksum = inet_chksum(echo, p->len);

		stw_ping_got = 0;
		start = HAL_GetTick();
		raw_sendto(pcb, p, &addr);
		pbuf_free(p);
		while (!stw_ping_got && ((HAL_GetTick() - start) < 2000))
			stw_service();
		if (stw_ping_got)
		{
			total += HAL_GetTick() - start;
			replies++;
		}
		if (i + 1 < count)
			stw_wait_ms(200);
	}
	raw_remove(pcb);
	if (replies == 0)
		return -2;
	return (MX_SINT16)(total / replies);
}

#endif	/* STARM_CAL_WIFI_C */

