# 🎵 MP3 Tag Reader & Editor

A command-line tool written in **C** that reads and edits **ID3v2.3** metadata (title, artist, album, year, content type, comment) in MP3 files.

> Project 2 – Team Emertxe (C Programming)

---

## 📖 About ID3 Tags

ID3 is a metadata container commonly embedded in MP3 files. It stores information such as the song title, artist, album, year and more inside the file itself.

| Version | Notes |
|---------|-------|
| ID3v1 | Fixed 128 bytes at the **end** of the file (`TAG` + title, artist, album, year, comment, genre) |
| ID3v2.2 | Starts at the file beginning, 3-character frame IDs |
| **ID3v2.3 / v2.4** | Starts at the file beginning, 4-character frame IDs *(this project targets v2.3)* |

### ID3v2 header (10 bytes)

| Field | Size | Description |
|-------|------|-------------|
| Identifier | 3 bytes | `"ID3"` |
| Version | 2 bytes | e.g. `03 00` for v2.3 |
| Flags | 1 byte | Header flags |
| Size | 4 bytes | Tag size (synchsafe) |

### ID3v2.3 frame header (10 bytes)

| Field | Size |
|-------|------|
| Frame ID | 4 bytes |
| Frame size | 4 bytes (big-endian) |
| Flags | 2 bytes |
| Encoding byte + content | `size` bytes |

### Frames supported

| Frame ID | Meaning | Edit option |
|----------|---------|-------------|
| `TIT2` | Title / song name | `-t` |
| `TPE1` | Artist | `-a` |
| `TALB` | Album | `-A` |
| `TYER` | Year | `-y` |
| `TCON` | Content type | `-m` |
| `COMM` | Comment | `-c` |

---

## ✨ Features

- 📄 **View** the ID3v2 tag contents of an MP3 file
- ✏️ **Edit** an individual tag (title, artist, album, year, content type, comment)
- 🆘 Built-in `--help` and basic argument/error handling
- 💾 Edited output is written to a separate file (`duplicate.mp3`), leaving the original untouched

---

## 📁 Project Structure

```
.
├── mp3_main.c      # Entry point – dispatches to view / edit
├── functions.c     # Command-line validation, endianness helper
├── mp3_view.c      # View (read) implementation
├── mp3_edit.c      # Edit implementation
├── mp3_header.h    # Struct, macros, function prototypes
├── sample.mp3      # Sample file for testing
└── README.md
```

---

## 🔧 Build

Requires `gcc` (Linux / WSL / macOS).

```bash
gcc mp3_main.c functions.c mp3_view.c mp3_edit.c -o a.out
```

---

## 🚀 Usage

### Help

```bash
./a.out --help
```

### View tags

```bash
./a.out -v sample.mp3
```

### Edit a tag

```bash
./a.out -e <option> "<new value>" <file.mp3>
```

| Option | Edits |
|--------|-------|
| `-t` | Song title |
| `-a` | Artist name |
| `-A` | Album name |
| `-y` | Year |
| `-m` | Content type |
| `-c` | Comment |

**Examples**

```bash
./a.out -e -t "My New Title" sample.mp3
./a.out -e -y 2014 sample.mp3
./a.out -e -a "Artist Name" sample.mp3
```

The modified file is saved as `duplicate.mp3`.

### Error handling

Running with no arguments prints the usage message:

```
------------------------------------------------------------------------------
ERROR: ./a.out : INVALID ARGUMENTS
USAGE : To view please pass like: ./a.out -v mp3filename
To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename
To get help pass like : ./a.out --help
------------------------------------------------------------------------------
```

---

## ⚙️ How It Works

**View**
1. Open the MP3 in binary mode and skip the 10-byte ID3v2 header.
2. For each frame: read the 4-byte frame ID, read the 4-byte size and convert it from big-endian to little-endian, skip the 2 flag bytes + 1 encoding byte.
3. Print `size - 1` bytes of content next to a readable label (Title, Artist, Album, …).

**Edit**
1. Copy the ID3 header and every frame before the target frame into `duplicate.mp3`.
2. At the target frame, write the new size and the new text, and skip the old content in the source file.
3. Copy the remainder of the file (remaining frames and audio data) byte by byte.

---

## ⚠️ Known Limitations / Future Improvements

- Only **ID3v2.3** is handled (no ID3v1 or v2.2/v2.4 support).
- Only the **first 6 frames** are processed, assuming they appear in a fixed order.
- Missing-argument and missing-file checks are minimal (e.g. `-v` or `-e` without enough arguments can read past `argv`; a failed `fopen` does not exit).
- The edit writes the new text length as the frame size; the spec requires `length + 1` (for the encoding byte), and the overall ID3 header size is not updated when the tag size changes.
- Output always goes to `duplicate.mp3` instead of optionally editing in place.
- Ideas: support `TCOM`/track/genre, parse all frames until padding, add a `Makefile`, add unit tests.

---

## 📚 References

- [ID3 – Wikipedia](http://en.wikipedia.org/wiki/ID3)
- [id3.org](http://id3.org)
- [ID3v2.3.0 specification](http://id3.org/id3v2.3.0)

---

## 👥 Team

**Team Emertxe** – MP3 Tag Reader & Editor (Project 2)

## 📝 License

Released under the [MIT License](LICENSE). *(Add a `LICENSE` file or change this to suit your project.)*
