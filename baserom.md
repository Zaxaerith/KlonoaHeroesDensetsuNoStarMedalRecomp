# Required original inputs

| Input | Required identity |
| --- | --- |
| Japan ROM | 16,777,216 bytes; title `KLONOAHEROES`; code `AK7J`; maker `AF`; ver `0`; checksum `0x33` |
| ROM CRC32 | `0xE7EADDCC` |
| ROM MD5 | `46d2a77e4fd8429e6b7bf79c0679770e` |
| ROM SHA-1 | `323465c8a36517a1e8b0dde2d500bbcd4c396d4e` |
| ROM SHA-256 | `cb3ff23fc56440efa97321a2cb93a87aacf05ae4214527972af3ce0f29834e63` |
| Retail GBA BIOS | 16,384 bytes |
| BIOS CRC32 | `0x81977335` |
| BIOS SHA-1 | `300c20df6731a33952ded8c436f7f186d25d3492` |

Detected cartridge save signature: `EEPROM_V122` at file offset `0x6AB04`.
`gbarecomp` `v0.4.1` defaults `SaveType::EEPROM` to 64 Kbit (`8192` bytes, 14-bit addressing) and adapts dynamically from observed EEPROM DMA request widths.

Both inputs must be supplied locally by the user. Neither ROM nor BIOS is
committed or downloaded by this repository.
