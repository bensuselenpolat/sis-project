#!/usr/bin/env bash
set -euo pipefail

APP="sis-app"
ID="987654321"
EMAIL_OLD="before@example.com"
EMAIL_NEW="after@example.com"

run_sis() {
    sudo docker exec "$APP" /app/build/sis "$@"
}

cleanup() {
    run_sis delete --id "$ID" >/dev/null 2>&1 || true
}

trap cleanup EXIT

echo "Starting SIS integration tests..."

# Ensure previous test data is absent
cleanup

# 1. Add student
run_sis add --id "$ID" --name Test --surname Student \
    --dept CSE --email "$EMAIL_OLD" >/dev/null
echo "PASS: Add student"

# 2. List student
output=$(run_sis list)
grep -q "$ID" <<< "$output"
echo "PASS: List student"

# 3. Partial email update
run_sis update --id "$ID" --email "$EMAIL_NEW" >/dev/null
echo "PASS: Partial update"

# 4. Verify updated email
output=$(run_sis list)
grep -q "$EMAIL_NEW" <<< "$output"
echo "PASS: Updated email verified"

# 5. Verify unchanged name
grep -q "Test" <<< "$output"
echo "PASS: Unchanged name verified"

# 6. Duplicate ID must fail
if run_sis add --id "$ID" --name Duplicate --surname Test \
    --dept CSE --email duplicate@example.com >/dev/null 2>&1; then
    echo "FAIL: Duplicate ID accepted"
    exit 1
fi
echo "PASS: Duplicate ID rejected"

# 7. Invalid email must fail
if run_sis update --id "$ID" --email invalid-email >/dev/null 2>&1; then
    echo "FAIL: Invalid email accepted"
    exit 1
fi
echo "PASS: Invalid email rejected"

# 8. Failed update must preserve original email
output=$(run_sis list)
grep -q "$EMAIL_NEW" <<< "$output"
echo "PASS: Failed update preserved data"

# 9. Delete student
run_sis delete --id "$ID" >/dev/null
echo "PASS: Delete student"

# 10. Verify deletion
output=$(run_sis list)
if grep -q "$ID" <<< "$output"; then
    echo "FAIL: Student still exists"
    exit 1
fi
echo "PASS: Deletion verified"

echo "All 10 integration checks passed."
