
#include <PubSubClient.h>
#include <ESP32httpUpdate.h>
#include <Config.h>

WiFiClient mqtt_client;
PubSubClient mqtt(mqtt_client);

int mqtt_last_publish_time = 0;
int mqtt_lastConnect = 0;
int mqtt_retries = 0;
bool mqtt_fail = false;

const char* setcurrent_command_topic = "homeassistant/number/Kikusui_PLZ164W/SetCurrent/command";
const char* dcload_command_topic = "homeassistant/switch/Kikusui_PLZ164W/DCLoadOutput/command";

void publish_HA_discovery() {
    const char* id = current_config.mqtt_client;

    String device_info = 
        "\"device\": {"
            "\"identifiers\": [\"Kikusui_PLZ164W\"], "
            "\"name\": \"Kikusui PLZ-164W\", "
            "\"model\": \"PLZ-164W\", "
            "\"manufacturer\": \"Kikusui\""
        "}";

    auto publish_with_delay = [&](const char* topic, String payload) {
        mqtt.publish(topic, payload.c_str(), true);
        mqtt.loop();
        delay(100);
    };

    String voltage_config = 
        "{"
        "\"name\": \"Voltage\", "
        "\"unique_id\": \"" + String(id) + "_volt\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/Voltage/state\", "
        "\"device_class\": \"voltage\", "
        "\"unit_of_measurement\": \"V\", "
        "\"state_class\": \"measurement\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/Voltage/config", voltage_config);

    String current_config = 
        "{"
        "\"name\": \"Current\", "
        "\"unique_id\": \"" + String(id) + "_curr\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/Current/state\", "
        "\"device_class\": \"current\", "
        "\"unit_of_measurement\": \"A\", "
        "\"state_class\": \"measurement\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/Current/config", current_config);
    
    String target_current_config = 
        "{"
        "\"name\": \"Target Current\", "
        "\"unique_id\": \"" + String(id) + "_Tar_curr\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/TargetCurrent/state\", "
        "\"device_class\": \"current\", "
        "\"unit_of_measurement\": \"A\", "
        "\"state_class\": \"measurement\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/TargetCurrent/config", target_current_config);
    
    String mode_config = 
        "{"
        "\"name\": \"Mode\", "
        "\"unique_id\": \"" + String(id) + "_mode\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/Mode/state\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/Mode/config", mode_config);

    String output_config = 
        "{"
        "\"name\": \"Output\", "
        "\"unique_id\": \"" + String(id) + "_output\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/Output/state\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/Output/config", output_config);

        String elapse_config = 
        "{"
        "\"name\": \"Elapse Time\", "
        "\"unique_id\": \"" + String(id) + "_etime\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/ElapseTime/state\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/ElapseTime/config", elapse_config);

    String setcurrent_config = 
        "{"
        "\"name\": \"Set Current\", "
        "\"unique_id\": \"" + String(id) + "_setcurrent\", "
        "\"command_topic\": \"homeassistant/number/Kikusui_PLZ164W/SetCurrent/command\", "
        "\"state_topic\": \"homeassistant/number/Kikusui_PLZ164W/SetCurrent/state\", "
        "\"min\": 0, "
        "\"max\": 33, "
        "\"step\": 0.01, "
        "\"unit_of_measurement\": \"A\", "
        "\"mode\": \"box\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/number/Kikusui_PLZ164W/SetCurrent/config", setcurrent_config);

    String dcload_config = 
        "{"
        "\"name\": \"DCLoad Output\", "
        "\"unique_id\": \"" + String(id) + "_dcloadoutput\", "
        "\"command_topic\": \"homeassistant/switch/Kikusui_PLZ164W/DCLoadOutput/command\", "
        "\"state_topic\": \"homeassistant/switch/Kikusui_PLZ164W/DCLoadOutput/state\", "
        "\"payload_on\": \"ON\", "
        "\"payload_off\": \"OFF\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/switch/Kikusui_PLZ164W/DCLoadOutput/config", dcload_config);

    String ip_config = 
        "{"
        "\"name\": \"IP Address\", "
        "\"unique_id\": \"" + String(id) + "_ip\", "
        "\"state_topic\": \"homeassistant/sensor/Kikusui_PLZ164W/IP/state\", "
        "\"icon\": \"mdi:ip-network\", "
        + device_info +
        "}";
    publish_with_delay("homeassistant/sensor/Kikusui_PLZ164W/IP/config", ip_config);
    
    mqtt.subscribe(setcurrent_command_topic);
    mqtt.subscribe(dcload_command_topic);
    mqtt.setCallback(callback);
}

void callback(char *topic, byte *payload, unsigned int length)
{
    // 创建独立的缓冲区，避免内存冲突
    char command[256];
    char topic_copy[128];
    char cmd[64];    
    // 安全地复制topic
    strncpy(topic_copy, topic, sizeof(topic_copy) - 1);
    topic_copy[sizeof(topic_copy) - 1] = '\0';
    
    // 安全地复制payload
    if (length >= sizeof(command)) {
        length = sizeof(command) - 1;
    }
    memcpy(command, payload, length);
    command[length] = '\0';
    
    Serial.printf("Topic: %s\n", topic_copy);
    Serial.printf("Command: %s\n", command);
    //mqtt_publish_string("ESP232_5/%s/", command);
    /*
    if (!strcmp(topic, command_topic))
    {
        // 处理 OTA 更新命令
        if (!strncmp(command, "http", 4))
        {
            snprintf(buf, sizeof(buf) - 1, "updating from: '%s'", command);
            mqtt.publish(response_topic, buf);

            ESPhttpUpdate.rebootOnUpdate(false);
            t_httpUpdate_return ret = ESPhttpUpdate.update(command);

            switch (ret)
            {
            case HTTP_UPDATE_FAILED:
                snprintf(buf, sizeof(buf) - 1, "HTTP_UPDATE_FAILED Error (%d): %s", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
                mqtt.publish(response_topic, buf);
                break;

            case HTTP_UPDATE_NO_UPDATES:
                snprintf(buf, sizeof(buf) - 1, "HTTP_UPDATE_NO_UPDATES");
                mqtt.publish(response_topic, buf);
                break;

            case HTTP_UPDATE_OK:
                snprintf(buf, sizeof(buf) - 1, "HTTP_UPDATE_OK");
                mqtt.publish(response_topic, buf);
                delay(500);
                ESP.restart();
                break;

            default:
                snprintf(buf, sizeof(buf) - 1, "update failed");
                mqtt.publish(response_topic, buf);
                break;
            }
        }
        else
        {
            snprintf(buf, sizeof(buf) - 1, "unknown command: '%s'", command);
            mqtt.publish(response_topic, buf);
        }
    }*/
    if (!strcmp(topic_copy, setcurrent_command_topic))
    {
        // 处理设定电流命令
        float new_current = atof(command);
        if (new_current >= 0 && new_current <= 33)
        {               
            sprintf(cmd,":SOUR:CURR %s",command);
            scpi_command(cmd, true, true, NULL);
        }
        else
        {
           // mqtt_publish_string("homeassistant/number/Kikusui_PLZ164W/SetCurrent/state", "Invalid");
        }
        scpi_command("MEAS:CURR?", true, true, &parse);
    }
    
    if (!strcmp(topic_copy, dcload_command_topic))
    {
        // 处理负载开关命令
        if (!strcmp(command, "ON"))
        {
            scpi_command("OUTPUT 1", false, true, NULL);
        }
        if (!strcmp(command, "OFF"))
        {
            scpi_command("OUTPUT 0", false, false, NULL);
        }
        scpi_command("OUTPUT?", true, true, &parse);
    }
}

void mqtt_setup()
{
    mqtt.setBufferSize(1024);
    mqtt.setCallback(callback);
}


void mqtt_publish_string_o(const char *name, const char *value)
{
    char path_buffer[128];
    sprintf(path_buffer, name, current_config.mqtt_client);

    if (!mqtt.publish(path_buffer, value))
    {
        mqtt_fail = true;
    }
    // Serial.printf("Published %s : %s\n", path_buffer, value);
}
void mqtt_publish_string(const char *name, const char *value)
{
//    char path_buffer[128];
//    sprintf(path_buffer, name);

    if (!mqtt.publish(name, value))
    {
        mqtt_fail = true;
    }
    // Serial.printf("Published %s : %s\n", path_buffer, value);
}

void mqtt_publish_float(const char *name, float value)
{
    char path_buffer[128];
    char buffer[32];

    sprintf(path_buffer, name, current_config.mqtt_client);
    sprintf(buffer, "%f", value);

    if (!mqtt.publish(path_buffer, buffer))
    {
        mqtt_fail = true;
    }
    // Serial.printf("Published %s : %s\n", path_buffer, buffer);
}

void mqtt_publish_int(const char *name, uint32_t value)
{
    char path_buffer[128];
    char buffer[32];

    if (value == 0x7FFFFFFF)
    {
        return;
    }
    sprintf(path_buffer, name, current_config.mqtt_client);
    sprintf(buffer, "%d", value);

    if (!mqtt.publish(path_buffer, buffer))
    {
        mqtt_fail = true;
    }
    // Serial.printf("Published %s : %s\n", path_buffer, buffer);
}

bool mqtt_loop()
{
    uint32_t time = millis();
    static int nextTime = 0;

#ifdef TESTMODE
    return false;
#endif
    if (mqtt_fail)
    {
        mqtt_fail = false;
        mqtt.disconnect();
    }

    MQTT_connect();

    if (!mqtt.connected())
    {
        return false;
    }

    mqtt.loop();

    if (time >= nextTime)
    {
        bool do_publish = false;

        if ((time - mqtt_last_publish_time) > 60000)
        {
            do_publish = true;
        }

        if (do_publish)
        {
            mqtt_last_publish_time = time;

            if (current_config.mqtt_publish & 1)
            {
            }
            if (current_config.mqtt_publish & 2)
            {
            }
            if (current_config.mqtt_publish & 4)
            {
            }
            if (current_config.mqtt_publish & 8)
            {
            }
        }

        if(current_config.mqtt_publish & 1)
        {
            nextTime = time + 1000;
        }
        if(current_config.mqtt_publish & 2)
        {
            nextTime = time + 250;
        }
    }

    return false;
}
void MQTT_connect()
{
    int curTime = millis();
    int8_t ret;

    if (strlen(current_config.mqtt_server) == 0 || WiFi.status() != WL_CONNECTED)
    {
        return;
    }

    mqtt.setServer(current_config.mqtt_server, current_config.mqtt_port);

    if (mqtt.connected())
    {
        return;  // 已连接就不重复连接
    }

    if ((mqtt_lastConnect != 0) && (curTime - mqtt_lastConnect < (1000 << mqtt_retries)))
    {
        return;
    }

    mqtt_lastConnect = curTime;

    //sprintf(command_topic, "tele/%s/command", current_config.mqtt_client);
    //sprintf(response_topic, "tele/%s/response", current_config.mqtt_client);

    ret = mqtt.connect(current_config.mqtt_client, current_config.mqtt_user, current_config.mqtt_password);

    if (!ret)
    {
        mqtt_retries = min(mqtt_retries + 1, 8);
        mqtt.disconnect();
        return;
    }

    // 连接成功
    mqtt_retries = 0;

    // 清空错误提示
    /*
    char error_topic[128];
    sprintf(error_topic, "feeds/string/%s/error", current_config.mqtt_client);
    mqtt_publish_string(error_topic, "");
    */
    // 触发 Home Assistant discovery
    publish_HA_discovery();
}
