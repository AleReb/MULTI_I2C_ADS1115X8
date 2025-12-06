# ESP32/ESP32-S3 Multi ADS1115 Reader (Dual I2C)

This project allows you to connect and read up to **8 ADS1115 Analog-to-Digital Converters (ADCs)** using a single ESP32 or ESP32-S3 microcontroller by utilizing **two separate I2C buses**.

Each I2C bus supports up to 4 ADS1115 devices (addresses 0x48, 0x49, 0x4A, 0x4B), giving a total of 8 devices (32 analog channels).

## Features
- **Dual I2C Support**: Uses ESP32's two hardware I2C peripherals.
- **Scalable**: Connect up to 8 ADS1115 modules.
- **Scanning**: Built-in I2C scanner to detect connected devices.
- **Reading**: Reads all 4 channels (Single-Ended) from each detected ADS1115.

## Configuration

By default, the code is configured for **ESP32-S3** with the following pins:

| Bus | SDA Pin | SCL Pin |
|---|---|---|
| I2C_0 | 8 | 9 |
| I2C_1 | 10 | 11 |

You can modify these pins in the code (`#define I2C0_SDA`, etc.) to match your specific board or if you are using a standard ESP32 (typically SDA=21, SCL=22 for the first bus).

## Requirements
- **Hardware**: ESP32 or ESP32-S3 development board.
- **Libraries**:
    - [Adafruit ADS1X15](https://github.com/adafruit/Adafruit_ADS1X15)

## Author
**Alejandro Rebolledo**
Email: arebolledo@udd.cl

## License / Licencia

This project is licensed under the **Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)**.
Este proyecto está bajo la licencia **Creative Commons Atribución-NoComercial 4.0 Internacional (CC BY-NC 4.0)**.

See the [LICENSE](LICENSE) file for details.

### Disclaimer / Descargo de Responsabilidad

**ENGLISH:**
This software is provided "as is", without warranty of any kind, express or implied, including but not limited to the warranties of merchantability, fitness for a particular purpose and noninfringement. In no event shall the authors or copyright holders be liable for any claim, damages or other liability, whether in an action of contract, tort or otherwise, arising from, out of or in connection with the software or the use or other dealings in the software. **Use this code at your own risk.**

**ESPAÑOL:**
Este software se proporciona "tal cual", sin garantía de ningún tipo, expresa o implícita, incluyendo pero no limitado a las garantías de comerciabilidad, idoneidad para un propósito particular y no infracción. En ningún caso los autores o titulares de los derechos de autor serán responsables de ninguna reclamación, daños u otra responsabilidad, ya sea en una acción de contrato, agravio o de otro modo, que surja de, fuera de o en conexión con el software o el uso u otro trato en el software. **El uso de este código es bajo su propio riesgo.**
