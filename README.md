# avx2-market-data-normalizer

> [!NOTE]
>  For UK/Europe.

### Packet Structure Optiq SBE

| Offset (Bytes) | Field Name | Data Type | Size | Notes |
| :--- | :--- | :--- | :--- | :--- |
| 0 - 7 | Standard Header | composite | 8 bytes | Contains blockLength, templateId, schemaId, and version. |
| 8 - 11 | msgSeqNum | uint32_t | 4 bytes | Message sequence number. |
| 12 - 19 | produceTime | uint64_t | 8 bytes | Timestamp when the exchange produced the message. |
| 20 - 27 | consumeTime | uint64_t | 8 bytes | Timestamp for internal consumption tracking. |
| 28 | eMM | uint8_t | 1 byte | Execution Market Mechanism enum. |
| 29 - 36 | eventId | uint64_t | 8 bytes | Unique identifier for the market event. |
| 37 - 44 | eventTime | uint64_t | 8 bytes | Timestamp of the event. |
| 45 | priceType | uint8_t | 1 byte | Enum indicating the type of price (e.g., Last Traded). |
| 46 - 49 | symbolIndex | uint32_t | 4 bytes | Internal instrument identifier. |
| 50 - 57 | price | int64_t | 8 bytes | The actual price value (requires applying implied decimal). |
| 58 - 65 | quantity | uint64_t | 8 bytes | The size/volume associated with the price update. |

---

> [!TIP]
> **Data Handling:**
> * **Timestamps:** These `uint64_t` values are likely in nanoseconds since the Unix epoch.
> * **Price Scaling:** Since the `price` is an `int64_t`, don't forget to divide by your schema's constant (usually 10^8 or 10^9) to get the actual decimal value.


### Packet Structure Optiq SBE
