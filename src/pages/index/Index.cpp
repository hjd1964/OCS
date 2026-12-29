// index ----------------------------------------------------------------------
#include "Index.h"
#if WEB_SERVER_DEFAULT_INSTANCE == ON
  #include "StatusTile.h"
  #include "WeatherTile.h"
  #include "PowerTile.h"
  #include "ThermostatTile.h"
  #include "LightTile.h"
  #include "RoofTile.h"
  #include "DomeTile.h"

  #include "../../libApp/relay/Relay.h"
  #include "../../observatory/roof/Roof.h"
  #include "../../observatory/dome/Dome.h"
  #include "../../observatory/safety/Safety.h"
  #include "../../observatory/thermostat/Thermostat.h"
  #if DEBUG_BUFFER == ON
    #include <TimeLib.h>
    extern int timeZone;
  #endif

  extern unsigned int __bss_end;
  extern unsigned int __heap_start;
  extern void *__brkval;

  void indexPage() {
    {
      char temp[256];

      // send the header
      www.setContentLength(CONTENT_LENGTH_UNKNOWN);
      www.sendHeader("Cache-Control", "no-cache");
      www.send(200, "text/html", String());

      // send a standard http response header with some css
      strcpy_P(temp, html_head_begin); www.sendContent(temp);
      strcpy_P(temp, html_main_css_begin); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a); www.sendContent(temp);
      strcpy_P(temp, html_main_css_b); www.sendContent(temp);
      strcpy_P(temp, html_main_css_misc); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a1); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a2); www.sendContent(temp);
      strcpy_P(temp, html_main_css_obsSwCtrl); www.sendContent(temp);
      strcpy_P(temp, html_main_css_obsWideSwCtrl); www.sendContent(temp);
      strcpy_P(temp, html_main_css_obsSwLine); www.sendContent(temp);
      strcpy_P(temp, html_main_css_obsControl); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons_left); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons_mid); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons_right); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons_attn); www.sendContent(temp);
      strcpy_P(temp, html_main_css_end); www.sendContent(temp);
      strcpy_P(temp, html_head_end); www.sendContent(temp);

      pageHeader(PAGE_INDEX);
    }

    #if STAT == ON
      statusTile();
    #endif
    #if WEATHER == ON
      weatherTile();
    #endif
    #if POWER == ON
      powerTile();
    #endif
    #if THERMOSTAT == ON
      thermostatTile();
    #endif
    #if LIGHT == ON
      lightTile();
    #endif
    #if ROOF == ON
      roofTile();
    #endif
    #if DOME == ON
      domeTile();
    #endif
    {
      char temp[340] = "";

      www.sendContent(F("</div>\r\n"));

      www.sendContent(F("<script>var ajaxPage='index.txt';</script>\n"));

      strcpy_P(temp, html_script_ajax_A);
      www.sendContent(temp);

      strcpy_P(temp, html_script_ajax_B);
      www.sendContent(temp);

      strcpy_P(temp, html_script_ajax_C);
      www.sendContent(temp);

      strcpy_P(temp, html_script_ajax_D);
      www.sendContent(temp);

      strcpy_P(temp, html_script_ajax_E);
      www.sendContent(temp);

      strcpy_P(temp, html_script_ajax_F);
      www.sendContent(temp);

      sprintf_P(temp, html_script_ajax_get, "index-ajax-get.txt");
      www.sendContent(temp);

      www.sendContent(F("</body></html>\r\n"));
      www.sendContent("");
    }
  }

  #if DEBUG_BUFFER == ON
    void debugPage() {
      char temp[384];
      www.setContentLength(CONTENT_LENGTH_UNKNOWN);
      www.sendHeader("Cache-Control", "no-cache");
      www.send(200, "text/html", String());

      strcpy_P(temp, html_head_begin); www.sendContent(temp);
      strcpy_P(temp, html_main_css_begin); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a); www.sendContent(temp);
      strcpy_P(temp, html_main_css_b); www.sendContent(temp);
      strcpy_P(temp, html_main_css_misc); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a1); www.sendContent(temp);
      strcpy_P(temp, html_main_css_a2); www.sendContent(temp);
      strcpy_P(temp, html_main_css_obsControl); www.sendContent(temp);
      strcpy_P(temp, html_main_css_debugControl); www.sendContent(temp);
      strcpy_P(temp, html_main_css_debugLog); www.sendContent(temp);
      strcpy_P(temp, html_main_css_buttons); www.sendContent(temp);
      strcpy_P(temp, html_main_css_end); www.sendContent(temp);
      strcpy_P(temp, html_head_end); www.sendContent(temp);
      pageHeader(PAGE_DEBUG);

      www.sendContent(F("<div class='obsControl debugControl'><b>Debug Log</b>"
        "<pre id='debugLog'></pre>"
        "<button type='button' id='debugClear'>Clear</button>"
        "</div>\n"
        "<script>(function(){var busy=false,cleared=0,last=0;"
        "document.getElementById('debugClear').onclick=function(){cleared=last;document.getElementById('debugLog').textContent='';};"
        "function poll(){if(busy)return;busy=true;"
        "fetch('debug-log.txt',{cache:'no-store'}).then(function(r){if(!r.ok)throw Error();return r.text();})"
        ".then(function(t){var e=document.getElementById('debugLog');"
        "var bottom=e.scrollHeight-e.scrollTop-e.clientHeight<20;"
        "var rows=t.split('\\n').filter(function(s){return s.indexOf('|')>=0;});"
        "if(rows.length && Number(rows[rows.length-1].split('|',1)[0])<last)cleared=0;"
        "var out=[];rows.forEach(function(s){var i=s.indexOf('|');"
        "var n=Number(s.slice(0,i));last=n;if(n>cleared)out.push(s.slice(i+1));});"
        "e.textContent=out.join('\\n');if(bottom)e.scrollTop=e.scrollHeight;})"
        ".catch(function(){}).then(function(){busy=false;});}poll();setInterval(poll,1000);})();</script>\n"));
      www.sendContent(F("</div></body></html>\r\n"));
      www.sendContent("");
    }

    // The shared FIFO has one consumer. Retain a separate web history so each
    // browser receives the same snapshot rather than consuming other views.
    void debugLogPage() {
      struct Record { uint32_t sequence; uint32_t timestamp; char line[64]; };
      static Record history[DEBUG_BUFFER_LINES + 1] = {};
      static uint16_t head = 0, count = 0;
      static uint32_t sequence = 0;
      char line[64];
      uint32_t timestamp;
      while (debugBuffer().pop(line, sizeof(line), &timestamp)) {
        if (count == DEBUG_BUFFER_LINES + 1) { head = (head + 1) % (DEBUG_BUFFER_LINES + 1); --count; }
        uint16_t tail = (head + count) % (DEBUG_BUFFER_LINES + 1);
        history[tail].sequence = ++sequence;
        history[tail].timestamp = timestamp;
        memcpy(history[tail].line, line, strlen(line) + 1);
        ++count;
      }

      www.setContentLength(CONTENT_LENGTH_UNKNOWN);
      www.sendHeader("Cache-Control", "no-cache");
      www.send(200, "text/plain", String());
      for (uint16_t i = 0; i < count; ++i) {
        Record &record = history[(head + i) % (DEBUG_BUFFER_LINES + 1)];
        char number[12];
        snprintf(number, sizeof(number), "%lu|", (unsigned long)record.sequence);
        www.sendContent(number);
        if (record.timestamp) {
          time_t t = (time_t)record.timestamp;
          #if TIME_DISPLAY == STD
            t += timeZone*SECS_PER_HOUR;
          #endif
          char stamp[24];
          snprintf(stamp, sizeof(stamp), "%04d-%02d-%02d %02d:%02d:%02d ", year(t), month(t), day(t), hour(t), minute(t), second(t));
          www.sendContent(stamp);
        } else {
          www.sendContent("---- -- -- --:--:-- ");
        }
        www.sendContent(record.line);
        www.sendContent("\n");
      }
      www.sendContent("");
    }
  #endif

  void indexAjax() {
    www.setContentLength(CONTENT_LENGTH_UNKNOWN);
    www.sendHeader("Cache-Control", "no-cache");
    www.send(200, "text/plain", String());

    #if STAT == ON
      statusTileAjax();
    #endif
    #if WEATHER == ON
      weatherTileAjax();
    #endif
    #if POWER == ON
      powerTileAjax();
    #endif
    #if THERMOSTAT == ON
      thermostatTileAjax();
    #endif
    #if LIGHT == ON
      lightTileAjax();
    #endif
    #if ROOF == ON
      roofTileAjax();
    #endif
    #if DOME == ON
      domeTileAjax();
    #endif

    www.sendContent("");
  }

  void indexAjaxGet() {
    www.setContentLength(CONTENT_LENGTH_UNKNOWN);
    www.sendHeader("Cache-Control", "no-cache");
    www.send(200, "text/plain", String());

    #if POWER == ON
      powerTileGet();
    #endif
    #if THERMOSTAT == ON
      thermostatTileGet();
    #endif
    #if LIGHT == ON
      lightTileGet();
    #endif
    #if ROOF == ON
      roofTileGet();
    #endif
    #if DOME == ON
      domeTileGet();
    #endif

    www.sendContent("");
  }

#endif
