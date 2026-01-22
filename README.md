# IJC - Project 2

Hash table library and word frequency counter.

## 📋 What It Does

- **Hash table library** - Custom hash table implementation in C
- **Word counter** - Count word frequencies (C and C++ versions)
- **Tail utility** - Display last N lines of a file

## 📁 Files

```
IJC_2/
├── htab.h                  # Hash table public interface
├── htab_private.h          # Hash table internal structure
├── htab_*.c                # Hash table implementation files
├── io.h/c                  # Input/output utilities
├── wordcount.c             # Word counter (C version)
├── wordcount.cpp           # Word counter (C++ version)
├── tail.c                  # Tail utility
└── Makefile                # Build file
```

## 🔨 How to Build

```bash
make          # Build everything
make test     # Run tests
make clean    # Remove build files
```

## 🚀 Usage

### Word Counter

Count word frequencies in text:

```bash
./wordcount < input.txt
./wordcount-dynamic < input.txt
```

**Output:**
```
hello: 5
world: 3
example: 2
```

### Tail Utility

Display last N lines:

```bash
./tail file.txt           # Last 10 lines (default)
./tail -n 5 file.txt      # Last 5 lines
cat file.txt | ./tail     # From stdin
```

## 🔧 Hash Table Library

**Functions:**
- `htab_init()` - Create new hash table
- `htab_lookup_add()` - Find or add item
- `htab_find()` - Find item by key
- `htab_erase()` - Remove item
- `htab_for_each()` - Iterate over all items
- `htab_clear()` - Remove all items
- `htab_free()` - Delete hash table
- `htab_size()` - Get number of items
- `htab_bucket_count()` - Get number of buckets
- `htab_statistics()` - Print statistics

**Hash function:** Custom hash function optimized for strings

## 🎓 Course Info

**Course**: IJC (The C Programming Language)  
**School**: FIT VUT Brno  
**Project**: Project 2 - Hash Tables

## ⚙️ Requirements

- GCC compiler
- G++ compiler (for C++ version)
- Make

## ✍️ Author

Mikuláš Lešiga (xlesigm00)

---

**Note**: Academic project - follow your school's academic integrity policy.
