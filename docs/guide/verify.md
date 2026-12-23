# Verify a download

This is not necessary to use Cubeulator. Use this page to make sure that a file is the file that this project made, and not
a different file with the same name.

You can find the commit and the workflow run that made each package. There are 2 different tests.
Windows and macOS do not use these tests. Thus, Windows SmartScreen and macOS Gatekeeper continue to show a warning
for the first start. The cause is that the installers do not have a Windows or Apple certificate. See
[Install the app](install.md#first-run).

## Build provenance, with no key

Each package has a
[GitHub build-provenance attestation](https://docs.github.com/actions/security-guides/using-artifact-attestations). The
attestation is a statement. The release workflow signs the statement through Sigstore with its temporary identity. The
statement records the repository, the commit and the workflow that made the file. Use the
[GitHub CLI](https://cli.github.com/) to verify it:

```sh
gh attestation verify Cubeulator-<version>-linux-x64.deb --repo iainchesworthlabs/cubeulator
```

If the result is satisfactory, the command prints the repository, the commit and the workflow. If not, do not use the file.

## The author's GPG signature

Each release also has `SHA512SUMS`, its signature `SHA512SUMS.asc` and a signature for each package and each
SBOM. The public key is not in the release. It is `docs/signing-key.asc` in the repository. Thus, a release cannot
show its origin without the repository. Get the key from there:

```sh
curl -fsSLO https://raw.githubusercontent.com/iainchesworthlabs/cubeulator/develop/docs/signing-key.asc
gpg --import signing-key.asc
gpg --verify SHA512SUMS.asc SHA512SUMS && sha512sum -c --ignore-missing SHA512SUMS
# or one file:
gpg --verify Cubeulator-<version>-linux-x64.deb.asc Cubeulator-<version>-linux-x64.deb
```

Compare the fingerprint of the key with the fingerprint in the table below before you use the key. You get the key from the
same location as the download. If only that location shows the fingerprint, the key does not show who made the release.

| | |
|---|---|
| Key | `Iain Chesworth Labs Releases`, ed25519, signing only |
| Fingerprint | `FD13 CB8C AC83 1664 8CD9  74D0 8149 254C 4189 4DBE` |
| Start date | 2026-10-22 |
| End date | 2028-10-21 |

This key signs all releases from 1.0.0-rc.1. It is also the key in `docs/signing-key.asc`. The author signed the
2 releases before it, 0.1.0-beta.1 and 0.2.0-beta.1, with a previous key, `Cubeulator Release Signing Key`. This previous
key is RSA 4096. Its start date is 2026-10-14 and its end date is 2031-10-13.

The fingerprint of the previous key is
`0CF2 A242 440A 7AF0 18A2  BFF3 03E2 D330 B299 EB46`. Those 2 releases had their key as a file with the name
`cubeulator-signing-key.asc` adjacent to the packages. For those releases, compare that key with the previous fingerprint.
The author made a tag for 0.2.0-beta.2 but did not publish it.

```sh
gpg --show-keys --fingerprint signing-key.asc
```

`gpg --verify` also prints a `Primary key fingerprint`. It gives a warning that the key has no signature from a person
that you know. This warning is usual. Compare the fingerprint above.

The 2 tests give different data. Provenance connects the file to *this repository and build*. The signature connects the
file to *the author's key*.

## The bills of materials

Each release has `Cubeulator-<version>.spdx.json` (SPDX 2.3) and `Cubeulator-<version>.cdx.json` (CycloneDX 1.6). For each
package, these files list all the components in the package, with their versions and licences. The bills of materials have
the same signatures and attestations as the packages. The
[security policy](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/SECURITY.md#the-sboms) on GitHub has the
commands. It also shows how to compare an attested bill of materials with the file that you downloaded.

## Next

Back to [Install the app](install.md).
