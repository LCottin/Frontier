
#!/usr/bin/env bash

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

ROOT_DIR="${1:?Usage: $0 <ROOT_DIR> <BUILD_DIR>}"
BUILD_DIR="${2:?Usage: $0 <ROOT_DIR> <BUILD_DIR>}"

COVERAGE_DIR="${BUILD_DIR}/coverage-report"
LCOV_DIR="${COVERAGE_DIR}/lcov"
GCOVR_DIR="${COVERAGE_DIR}/gcovr"

COVERAGE_FILENAME="${COVERAGE_DIR}/coverage.info"
COVERAGE_TITLE="FRONTIER — Code Coverage"

SOURCE_DIR="${ROOT_DIR}/dev"

# ---------------------------------------------------------------------------
# Prepare directories
# ---------------------------------------------------------------------------

mkdir -p "${LCOV_DIR}" "${GCOVR_DIR}"

echo "\nGenerating FRONTIER coverage report..."

# ---------------------------------------------------------------------------
# LCOV report
# ---------------------------------------------------------------------------

# lcov --capture \
#     --directory "${BUILD_DIR}" \
#     --output-file "${COVERAGE_FILENAME}" \
#     --rc branch_coverage=1 \
#     --include "${SOURCE_DIR}/*" \
#     --exclude '*/tests/*' \
#     --gcov-tool gcov-14 \
#     --exclude '*/integration/*' \
#     --exclude '*/_deps/*'

# genhtml "${COVERAGE_FILENAME}" \
#     --output-directory "${LCOV_DIR}" \
#     --branch-coverage \
#     --legend \
#     --show-details \
#     --prefix "${SOURCE_DIR}" \
#     --title "${COVERAGE_TITLE}" \
#     --function-coverage

# ---------------------------------------------------------------------------
# GCOVR report
# ---------------------------------------------------------------------------

gcovr \
    --root "${SOURCE_DIR}" \
    --object-directory "${BUILD_DIR}" \
    --filter "${SOURCE_DIR}/core" \
    --filter "${SOURCE_DIR}/rendering" \
    --exclude '.*\/tests\/.*' \
    --exclude '.*\/integration\/.*' \
    --exclude '.*\/_deps\/.*' \
    --txt-metric branch \
    --exclude-throw-branches \
    --html-nested "${GCOVR_DIR}/index.html" \
    --html-title "${COVERAGE_TITLE}" \
    --gcov-executable gcov-14 \
    --cobertura ${COVERAGE_DIR}/coverage.xml \
    --txt "${GCOVR_DIR}/coverage.txt" \
    --txt-metric branch

# ---------------------------------------------------------------------------
# Summary
# ---------------------------------------------------------------------------

echo "  GCOVR: ${GCOVR_DIR}/index.html"
# echo "  LCOV : ${LCOV_DIR}/index.html"
echo
