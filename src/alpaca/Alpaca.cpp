// -----------------------------------------------------------------------------------
// Alpaca generic functions

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON

#include <stdlib.h>
#include <ArduinoJson.h>
#include "Alpaca.h"

JsonDocument alpacaJsonDoc;
uint32_t alpacaServerTransactionID = 0;

// common

// looks up lower case get argument from webserver and returns lower case value string 
String alpacaArgLowerCase(String id) {
  int j = apc.args();
  for (int i = 0; i < j; i++) {
    String name = apc.argName(i);
    name.toLowerCase();
    if (id == name) {
      String value = apc.arg(i);
      value.toLowerCase();
      return value;
    }
  }
  return EmptyStr;
}

// Missing IDs retain the existing default of zero; supplied IDs must be uint32 decimals.
static bool alpacaParseId(const String &text, uint32_t &value) {
  uint32_t parsed = 0;
  for (unsigned int i = 0; i < text.length(); i++) {
    if (text[i] < '0' || text[i] > '9' || parsed > (UINT32_MAX - (text[i] - '0'))/10) return false;
    parsed = parsed*10 + text[i] - '0';
  }
  value = parsed;
  return true;
}

void AlpacaConnection::handleConnected() {
  if (!alpacaJsonStart(HTTP_GET, HTTP_PUT)) return;
  if (apc.method() == HTTP_GET) {
    alpacaJsonDoc["Value"] = isConnected();
    alpacaJsonFinish(NoException, "");
    return;
  }
  String connected = alpacaArgLowerCase("connected");
  if (!connected.equals("true") && !connected.equals("false")) {
    alpacaJsonFinish(InvalidValueException, InvalidValueMessage);
    return;
  }

  // Requests without a ClientID share client 0.
  String id = alpacaArgLowerCase("clientid");
  uint32_t clientId;
  if (!alpacaParseId(id, clientId)) {
    alpacaJsonFinish(InvalidValueException, "Invalid ClientID");
    return;
  }

  uint8_t index = 0;
  while (index < count && clients[index] != clientId) index++;
  if (connected.equals("true")) {
    if (index == count) {
      if (count == capacity) {
        alpacaJsonFinish(InvalidOperationException, "Too many connected clients");
        return;
      }
      clients[count++] = clientId;
    }
  } else if (index < count) {
    clients[index] = clients[--count];
  }
  alpacaJsonFinish(NoException, "");
}

// Validate the HTTP method before starting a JSON response.
bool alpacaJsonStart(int method, int alternate) {
  if (apc.method() != method && apc.method() != alternate) {
    handleRequestFailed();
    return false;
  }
  apc.setContentLength(CONTENT_LENGTH_UNKNOWN);
  apc.send(200, "application/json", String());
  alpacaJsonDoc.clear();
  uint32_t clientTransactionId;
  if (!alpacaParseId(alpacaArgLowerCase("clienttransactionid"), clientTransactionId)) {
    alpacaJsonFinish(InvalidValueException, "Invalid ClientTransactionID");
    return false;
  }
  return true;
}

// Finish the JSON response.
void alpacaJsonFinish(int errorNumber, String errorMessage) {
  alpacaJsonDoc["ServerTransactionID"] = alpacaServerTransactionID++;
  String v = alpacaArgLowerCase("clienttransactionid");
  uint32_t clientTransactionId = 0;
  alpacaParseId(v, clientTransactionId);
  alpacaJsonDoc["ClientTransactionID"] = clientTransactionId;
  alpacaJsonDoc["ErrorNumber"] = errorNumber;
  alpacaJsonDoc["ErrorMessage"] = errorMessage;
  String result;
  serializeJson(alpacaJsonDoc, result);
  apc.sendContent(result);
  apc.sendContent("");
}

void alpacaMethodNotImplemented() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  alpacaJsonDoc["Value"] = "";
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaDescription() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = "ONCUE OCS w/" PINMAP_STR;
  alpacaJsonFinish(NoException, "");
}

void alpacaDriverInfo() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = "OCS Alpaca Driver for Dome, Observing Conditions, Safety, and Switch version " ALPACA_DRIVER_VERSION;
  alpacaJsonFinish(NoException, "");
}

void alpacaDriverVersion() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = ALPACA_DRIVER_VERSION;
  alpacaJsonFinish(NoException, "");
}

void alpacaInterfaceVersion(int version) {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = version;
  alpacaJsonFinish(NoException, "");
}

void alpacaName() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = "OCS Alpaca Driver";
  alpacaJsonFinish(NoException, "");
}

// common defaults

void alpacaDefaultAction() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  alpacaJsonDoc["Value"] = "";
  alpacaJsonFinish(NotImplementedException, "Action Not Implemented");
}

void alpacaDefaultSupportedActions() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"].to<JsonArray>();
  alpacaJsonFinish(NoException, "");
}

#endif
