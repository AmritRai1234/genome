/*
 * PlumbrC Genomics — Real Data Scanner (Full Suite)
 * Scans 54 actual pathogen genomes from NCBI GenBank
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dna.h"

static int total_detected = 0;
static int total_scanned = 0;
static size_t total_bases = 0;
static size_t total_matches = 0;

static void scan_file(const char *path, const char *label) {
  dna_config_t cfg = {.quiet = 1};
  dna_scanner_t *s = dna_scanner_new(&cfg);
  if (!s) return;

  total_scanned++;

  dna_match_t *matches = NULL;
  size_t count = 0;
  int rc = dna_scan_fastq(s, path, &matches, &count);
  if (rc < 0) {
    printf("  ⚠️  %-38s  FILE NOT FOUND\n", label);
    dna_scanner_free(s);
    return;
  }

  dna_stats_t stats = dna_scanner_stats(s);
  total_bases += stats.bases_scanned;
  total_matches += count;

  if (count > 0) {
    total_detected++;
    printf("  ✅ %-38s  %zu hit(s)  ", label, count);
    printf("[%s:%s]", matches[0].pathogen_name, matches[0].gene);
    if (count > 1) printf(" +%zu", count - 1);
    printf("\n");
  } else {
    printf("  ❌ %-38s  0 hits\n", label);
  }

  free(matches);
  dna_scanner_free(s);
}

int main(void) {
  printf("\n");
  printf("╔═══════════════════════════════════════════════════════════════════╗\n");
  printf("║        PlumbrC Genomics — Complete Pathogen Genome Scan          ║\n");
  printf("║        54 real NCBI genomes × 162 pathogen signatures            ║\n");
  printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");

  struct timespec t0, t1;
  clock_gettime(CLOCK_MONOTONIC, &t0);

  /* ═══ VIRUSES (24) ═══ */
  printf("═══ VIRUSES (%d genomes) ══════════════════════════════════════════\n", 24);

  scan_file("tests/data/sarscov2.fasta",        "SARS-CoV-2 (COVID-19)");
  scan_file("tests/data/mers.fasta",            "MERS-CoV");
  scan_file("tests/data/hiv1.fasta",            "HIV-1");
  scan_file("tests/data/hbv.fasta",             "Hepatitis B (HBV)");
  scan_file("tests/data/hcv.fasta",             "Hepatitis C (HCV)");
  scan_file("tests/data/influenza_a_h1n1.fasta","Influenza A H1N1");
  scan_file("tests/data/rsv.fasta",             "RSV");
  scan_file("tests/data/ebola.fasta",           "Ebola virus");
  scan_file("tests/data/marburg.fasta",         "Marburg virus");
  scan_file("tests/data/dengue.fasta",          "Dengue virus");
  scan_file("tests/data/zika.fasta",            "Zika virus");
  scan_file("tests/data/monkeypox.fasta",       "Monkeypox (Mpox)");
  scan_file("tests/data/rabies.fasta",          "Rabies virus");
  scan_file("tests/data/norovirus.fasta",       "Norovirus");
  scan_file("tests/data/hpv16.fasta",           "HPV-16");
  scan_file("tests/data/westnile.fasta",        "West Nile virus");
  scan_file("tests/data/measles.fasta",         "Measles virus");
  scan_file("tests/data/mumps.fasta",           "Mumps virus");
  scan_file("tests/data/varicella.fasta",       "Varicella-zoster (VZV)");
  scan_file("tests/data/ebv.fasta",             "Epstein-Barr virus (EBV)");
  scan_file("tests/data/rotavirus.fasta",       "Rotavirus A");
  scan_file("tests/data/adenovirus.fasta",      "Adenovirus type 5");
  scan_file("tests/data/chikungunya.fasta",     "Chikungunya virus");
  scan_file("tests/data/yellowfever.fasta",     "Yellow Fever virus");
  scan_file("tests/data/hantavirus.fasta",      "Hantavirus");
  scan_file("tests/data/lassa.fasta",           "Lassa fever virus");
  scan_file("tests/data/rvfv.fasta",            "Rift Valley Fever virus");
  scan_file("tests/data/cchfv.fasta",           "CCHF virus");
  scan_file("tests/data/japanese_enceph.fasta",  "Japanese Encephalitis");

  /* ═══ BACTERIA (17) ═══ */
  printf("\n═══ BACTERIA (%d genomes) ════════════════════════════════════════\n", 17);

  scan_file("tests/data/mrsa_meca.fasta",       "MRSA (mecA)");
  scan_file("tests/data/ecoli_o157.fasta",      "E. coli O157:H7");
  scan_file("tests/data/mtb.fasta",             "M. tuberculosis");
  scan_file("tests/data/salmonella.fasta",      "Salmonella enterica");
  scan_file("tests/data/cdiff.fasta",           "C. difficile");
  scan_file("tests/data/strep_pneumo.fasta",    "S. pneumoniae");
  scan_file("tests/data/pertussis.fasta",       "B. pertussis");
  scan_file("tests/data/cholera.fasta",         "V. cholerae");
  scan_file("tests/data/gonorrhoeae.fasta",     "N. gonorrhoeae");
  scan_file("tests/data/hpylori.fasta",         "H. pylori");
  scan_file("tests/data/listeria.fasta",        "L. monocytogenes");
  scan_file("tests/data/campylobacter.fasta",   "C. jejuni");
  scan_file("tests/data/legionella.fasta",      "L. pneumophila");
  scan_file("tests/data/plague.fasta",          "Y. pestis (plague)");
  scan_file("tests/data/lyme.fasta",            "B. burgdorferi (Lyme)");
  scan_file("tests/data/chlamydia.fasta",       "C. trachomatis");
  scan_file("tests/data/acinetobacter.fasta",   "A. baumannii");
  scan_file("tests/data/klebsiella.fasta",      "K. pneumoniae");
  scan_file("tests/data/pseudomonas.fasta",     "P. aeruginosa");
  scan_file("tests/data/enterococcus.fasta",    "E. faecalis");
  scan_file("tests/data/rickettsia.fasta",      "R. rickettsii (RMSF)");
  scan_file("tests/data/shigella.fasta",        "S. flexneri");
  scan_file("tests/data/meningitidis.fasta",    "N. meningitidis");

  /* ═══ EUKARYOTES (8) ═══ */
  printf("\n═══ EUKARYOTES / FUNGI / PARASITES ═══════════════════════════════\n");

  scan_file("tests/data/candida_auris.fasta",   "Candida auris");
  scan_file("tests/data/malaria_chr1.fasta",    "P. falciparum (malaria)");
  scan_file("tests/data/toxoplasma.fasta",      "T. gondii");
  scan_file("tests/data/aspergillus.fasta",     "A. fumigatus");
  scan_file("tests/data/leishmania.fasta",      "L. donovani");
  scan_file("tests/data/giardia.fasta",         "G. lamblia");
  scan_file("tests/data/cryptococcus.fasta",    "C. neoformans");

  clock_gettime(CLOCK_MONOTONIC, &t1);
  double elapsed = (double)(t1.tv_sec - t0.tv_sec) +
                   (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;

  printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
  printf("║  RESULTS: %d/%d genomes detected                                 ║\n",
         total_detected, total_scanned);
  printf("║  Total matches: %zu  │  Data: %.1f MB  │  Time: %.2fs            ║\n",
         total_matches, (double)total_bases / 1e6, elapsed);
  printf("║  Speed: %.1f MB/sec (debug build, unoptimized)                   ║\n",
         (double)total_bases / 1e6 / elapsed);
  printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");

  return 0;
}
