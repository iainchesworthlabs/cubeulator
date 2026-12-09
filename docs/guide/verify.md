# Verifying a download

You do not need to do this to use Cubeulator. Use this page to check that a file is the file that this project
built, and not a different file with the same name.

You can trace every released package to the commit and the workflow run that built it. There are 2 independent checks.
Your operating system does not use either check. So Windows SmartScreen and macOS Gatekeeper still ask you the first time.
The reason is that Cubeulator does not sign the installers with a Windows or Apple certificate yet. See
[Installing](install.md#first-run).

## Build provenance, with no key

Each package has a
[GitHub build-provenance attestation](https://docs.github.com/actions/security-guides/using-artifact-attestations). The
attestation is a statement. The release workflow signs the statement through Sigstore with its short-lived identity. The
statement records the repository, the commit and the workflow that built the file. Use the
[GitHub CLI](https://cli.github.com/) to check it:

```sh
gh attestation verify Cubeulator-<version>-linux-x64.deb --repo iainchesworthlabs/cubeulator
```

If the check passes, the command prints the repository, the commit and the workflow. Reject a file that does not verify.

## The author's GPG signature

Each release also has `SHA512SUMS`, its detached signature `SHA512SUMS.asc` and a signature for every package and each
SBOM. The public key is not in the release. It is `docs/signing-key.asc` in the repository, so a release cannot prove its
own origin. Fetch the key from there:

```sh
curl -fsSLO https://raw.githubusercontent.com/iainchesworthlabs/cubeulator/develop/docs/signing-key.asc
gpg --import signing-key.asc
gpg --verify SHA512SUMS.asc SHA512SUMS && sha512sum -c --ignore-missing SHA512SUMS
# or one file:
gpg --verify Cubeulator-<version>-linux-x64.deb.asc Cubeulator-<version>-linux-x64.deb
```

Compare the fingerprint of the key with the fingerprint in the table below before you trust the key. You fetch the key from the
same place as the download. If that place is the only place that shows the fingerprint, the key does not show who made
the release.

| | |
|---|---|
| Key | `Iain Chesworth Labs Releases`, ed25519, signing only |
| Fingerprint | `FD13 CB8C AC83 1664 8CD9  74D0 8149 254C 4189 4DBE` |
| Created | 2026-10-22 |
| Expires | 2028-10-21 |

This key signs every release from 1.0.0-rc.1 and later. It is also the key in `docs/signing-key.asc`. The author signed the
2 releases before it, 0.1.0-beta.1 and 0.2.0-beta.1, with an earlier key, `Cubeulator Release Signing Key`. This earlier key
is RSA 4096. The author created it on 2026-10-14. It expires on 2031-10-13.

The fingerprint of the earlier key is
`0CF2 A242 440A 7AF0 18A2  BFF3 03E2 D330 B299 EB46`. Those 2 releases had their key as a file named
`cubeulator-signing-key.asc` next to the packages. For those releases, compare that key with the earlier fingerprint. The
author tagged 0.2.0-beta.2 but never published it.

```sh
gpg --show-keys --fingerprint signing-key.asc
```

`gpg --verify` also prints a `Primary key fingerprint`. It warns that no one you trust certified the key. This warning is
normal. Compare the fingerprint above.

The 2 checks answer different questions. Provenance ties the bytes to *this repository and build*. The signature ties the
bytes to *the author's key*.

## The bills of materials

Each release has `Cubeulator-<version>.spdx.json` (SPDX 2.3) and `Cubeulator-<version>.cdx.json` (CycloneDX 1.6). For each
package, these files list every component that ships inside the package, with its version and licence. The author signs and
attests them in the same way as the packages. The
[security policy](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/SECURITY.md#the-sboms) on GitHub has the
commands. It also shows how to compare an attested bill of materials with the file you downloaded.

## Next

Back to [Installing](install.md).
