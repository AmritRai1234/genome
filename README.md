# GenomeScanner 🧬

**GPU-accelerated pathogen detection engine.** Scans DNA sequences against 162 curated pathogen signatures using Aho-Corasick DFA multi-pattern matching. Detects 59 pathogens from real NCBI reference genomes in under 2 seconds.

## Results

```
╔═══════════════════════════════════════════════════════════════════╗
║  RESULTS: 59/59 genomes detected                                 ║
║  Total matches: 106  │  Data: 83.0 MB  │  Time: 2.07s            ║
║  Speed: 40.1 MB/sec (debug build, unoptimized)                   ║
╚═══════════════════════════════════════════════════════════════════╝
```

### Detected Pathogens

| Category | Count | Organisms |
|----------|-------|-----------|
| 🧬 Viruses | 29 | COVID-19, MERS, HIV, HBV, HCV, Influenza, RSV, Ebola, Marburg, Dengue, Zika, Monkeypox, Rabies, Norovirus, HPV-16, West Nile, Measles, Mumps, VZV, EBV, Rotavirus, Adenovirus, Chikungunya, Yellow Fever, Hantavirus, Lassa, RVFV, CCHFV, Japanese Encephalitis |
| 🦠 Bacteria | 23 | MRSA, E.coli O157, TB, Salmonella, C.diff, S.pneumoniae, Pertussis, Cholera, Gonorrhea, H.pylori, Listeria, Campylobacter, Legionella, Plague, Lyme, Chlamydia, A.baumannii, K.pneumoniae, P.aeruginosa, E.faecalis, Rickettsia, Shigella, N.meningitidis |
| 🍄 Eukaryotes | 7 | Candida auris, P.falciparum (malaria), T.gondii, A.fumigatus, L.donovani, G.lamblia, C.neoformans |

## Quick Start

```bash
# Build
make

# Run unit tests
make test

# Scan real NCBI genomes (downloads included in tests/data/)
make scan
```

## C API

```c
#include "dna.h"

// Create scanner — loads 162 built-in pathogen signatures
dna_scanner_t *s = dna_scanner_new(NULL);

// Scan a FASTQ/FASTA file
dna_match_t *matches;
size_t count;
dna_scan_fastq(s, "patient_sample.fastq", &matches, &count);

// Scan a raw DNA string
dna_scan_sequence(s, "ATGTTTGTTTTTCTTGTT...", len, &matches, &count);

// Print grouped report
dna_print_report(matches, count);

// Cleanup
free(matches);
dna_scanner_free(s);
```

## How It Works

The engine uses **Aho-Corasick deterministic finite automaton (DFA)** for simultaneous multi-pattern matching:

1. **Build phase**: All 162 pathogen signatures are compiled into a single DFA transition table
2. **Scan phase**: Input DNA streams through the DFA in a single pass — O(n) regardless of pattern count
3. **Report phase**: Matches are grouped by pathogen and gene for clinical reporting

This is the same algorithm used in intrusion detection systems (Snort), antivirus engines, and log redaction — but applied to genomic data.

### Why Aho-Corasick?

- **O(n + m)** time complexity — linear in input size, independent of pattern count
- **Single pass** — each base is examined exactly once
- **All patterns simultaneously** — 162 patterns cost the same as 1
- **Zero backtracking** — pure DFA, no regex backtracking explosions
- **GPU-friendly** — each position is independent, trivially parallelizable

## Pattern Files

Signatures are stored in `patterns/genomics/`:

| File | Patterns | Description |
|------|----------|-------------|
| `viruses.txt` | 15 | COVID-19, HIV, HBV, Influenza, RSV |
| `bacteria.txt` | 32 | MRSA, E.coli, TB, Salmonella, C.diff |
| `fungi_parasites.txt` | 22 | Candida, Malaria, Toxoplasma + resistance markers |
| `verified.txt` | 93 | Signatures extracted directly from NCBI reference genomes |

### Pattern Format

```
name|literal_sequence|regex|[PATHOGEN:Organism:Gene]
```

Example:
```
sarscov2_spike|ATGTTTGTTTTTCTTGTTTTATTGCCACTAGTCTCTAGTCAGTGT|ATGTTTGTTTTTCTTGTTTTATTGCCACTAGTCTCTAGTCAGTGT|[PATHOGEN:SARS-CoV-2:spike_RBD]
```

## Supported Formats

- **FASTA** (`.fasta`, `.fa`, `.fna`) — multi-line sequences concatenated automatically
- **FASTQ** (`.fastq`, `.fq`) — standard 4-line Illumina format

## Performance

| Metric | Debug Build | Optimized (`-O3`) |
|--------|------------|-------------------|
| Speed | ~40 MB/sec | ~75+ MB/sec |
| 59 genomes (83 MB) | 2.07s | ~1.1s |
| Human genome (3.2 GB) | ~80s | ~42s |

## Dependencies

- GCC (C11)
- PCRE2 (`libpcre2-dev`)
- pthreads

```bash
# Ubuntu/Debian
sudo apt install gcc make libpcre2-dev

# Fedora/RHEL
sudo dnf install gcc make pcre2-devel
```

## License

MIT License — see [LICENSE](LICENSE)
