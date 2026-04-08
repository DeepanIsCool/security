import os
import html

# Files to read
openssl_file = "OpenSSL_Lab_Manual.txt"
cmd_file = "cmd.txt"
ciphers_dir = "modified_ciphers"

html_content = """<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Cyber Laboratory Manual</title>
</head>
<body style="background-color: black; color: white; font-family: monospace; margin: 20px;">

<h1>Cyber Security - Programs and Manual</h1>

<h2>Table of Contents</h2>
<ul>
    <li><a href="#openssl" style="color: white;">OpenSSL Laboratory Manual</a></li>
    <li><a href="#networking" style="color: white;">Networking Commands</a></li>
    <li><a href="#ciphers" style="color: white;">Cryptography Programs (C)</a>
        <ul>
"""

ciphers = [
    ("AES", "aes.c"),
    ("Caesar Cipher", "caesar.c"),
    ("DES", "des.c"),
    ("Double Columnar Transposition", "double_columnar_transposition.c"),
    ("Hill Cipher", "hill.c"),
    ("Monoalphabetic Cipher", "monoalphabetic.c"),
    ("Playfair Cipher", "playfair.c"),
    ("Single Columnar Transposition", "single_columnar_transposition.c"),
    ("Vigenere Cipher", "vigenere.c")
]

for name, file in ciphers:
    html_content += f'            <li><a href="#{file}" style="color: white;">{name}</a></li>\n'

html_content += """        </ul>
    </li>
</ul>

<hr style="border-color: white;">

<h2 id="openssl">OpenSSL Laboratory Manual</h2>
"""

# Read OpenSSL
with open(openssl_file, "r", encoding="utf-8") as f:
    openssl_text = f.read()

# I want to put the contents inside a <pre> tag for simple formatting since it's "just text"
html_content += f"<pre style='white-space: pre-wrap; font-family: inherit;'>\n{html.escape(openssl_text)}\n</pre>\n"

html_content += """<hr style="border-color: white;">

<h2 id="networking">Networking Commands</h2>
"""

# Read cmd.txt
with open(cmd_file, "r", encoding="utf-8") as f:
    cmd_text = f.read()

html_content += f"<pre style='white-space: pre-wrap; font-family: inherit;'>\n{html.escape(cmd_text)}\n</pre>\n"

html_content += """<hr style="border-color: white;">

<h2 id="ciphers">Cryptography Programs (C)</h2>
"""

# Read ciphers
for name, file in ciphers:
    html_content += f'<h3 id="{file}">{name} ({file})</h3>\n'
    html_content += "<pre style='white-space: pre-wrap; font-family: inherit;'>\n"
    
    path = os.path.join(ciphers_dir, file)
    if os.path.exists(path):
        with open(path, "r", encoding="utf-8") as f:
            code = f.read()
        html_content += html.escape(code)
    else:
        html_content += "File not found."
    
    html_content += "\n</pre>\n<br>\n"


html_content += """
</body>
</html>
"""

with open("index.html", "w", encoding="utf-8") as f:
    f.write(html_content)

print("Generated index.html successfully.")
