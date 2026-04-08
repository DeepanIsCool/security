import os
import html

openssl_file = "OpenSSL_Lab_Manual.txt"
cmd_file = "cmd.txt"
ciphers_dir = "modified_ciphers"

html_content = """<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Terminal</title>
    <style>
        body {
            margin: 0;
            padding: 0;
            background-color: #300a24;
            color: #ffffff;
            font-family: 'Ubuntu Mono', 'Consolas', 'Courier New', monospace;
            font-size: 15px;
            overflow: hidden;
            line-height: 1.2;
        }
        ::selection {
            background: #b54a00;
            color: white;
        }
        /* Top GNOME Bar */
        .gnome-top-bar {
            height: 27px;
            background-color: #000000;
            display: flex;
            align-items: center;
            justify-content: center;
            position: fixed;
            top: 0;
            left: 0;
            right: 0;
            z-index: 100;
            font-family: 'Ubuntu', sans-serif;
            font-size: 14px;
        }
        .gnome-time {
            font-weight: bold;
        }
        .gnome-icons {
            position: absolute;
            right: 15px;
            letter-spacing: 5px;
            font-size: 14px;
            filter: invert(1);
            /* Some generic icons to mimic status */
            content: "⚙️ 🛜 🔋 ⏻";
        }
        /* Terminal Title Bar */
        .term-title-bar {
            height: 40px;
            background-color: #2b1124;
            border-bottom: 1px solid #1a0513;
            display: flex;
            align-items: center;
            position: fixed;
            top: 27px;
            left: 0;
            right: 0;
            z-index: 100;
            font-family: 'Ubuntu', sans-serif;
        }
        .term-title {
            flex-grow: 1;
            text-align: center;
            font-size: 14px;
            color: #eeeeee;
            font-weight: bold;
        }
        .term-controls {
            position: absolute;
            right: 15px;
            display: flex;
            gap: 15px;
            align-items: center;
        }
        .term-control-btn {
            color: #aaa;
            font-size: 14px;
            cursor: pointer;
        }
        .term-control-btn.close {
            background-color: #cc0000;
            color: #550000;
            border-radius: 50%;
            width: 20px;
            height: 20px;
            display: flex;
            justify-content: center;
            align-items: center;
            font-size: 12px;
        }
        
        .term-tabs {
            position: absolute;
            left: 15px;
            color: white;
            font-size: 14px;
            border: 1px solid #555;
            padding: 2px 5px;
            border-radius: 3px;
        }

        /* Terminal Body */
        .term-body {
            position: absolute;
            top: 67px;
            bottom: 0;
            left: 0;
            right: 0;
            overflow-y: auto;
            padding: 5px 10px;
            padding-bottom: 50px;
        }
        .term-body::-webkit-scrollbar {
            width: 10px;
            background-color: #1e0616;
        }
        .term-body::-webkit-scrollbar-thumb {
            background-color: #552144;
            border-radius: 5px;
        }
        
        a {
            color: #ffffff;
            text-decoration: none;
        }
        a:hover {
            text-decoration: underline;
        }
        .prompt {
            white-space: pre;
        }
        .prompt .user { color: #8ae234; font-weight: bold; }
        .prompt .colon { color: #ffffff; font-weight: bold; }
        .prompt .dir { color: #729fcf; font-weight: bold; }
        .prompt .doll { color: #ffffff; font-weight: bold; }
    </style>
</head>
<body>

    <div class="gnome-top-bar">
        <div class="gnome-time" id="clock">Mar 9 10:01</div>
        <div class="gnome-icons">
            ⚙️ 🛜 🔋 ⏻
        </div>
    </div>

    <div class="term-title-bar">
        <div class="term-tabs">☌</div>
        <div class="term-title">iem@iem-MS-7D82: ~</div>
        <div class="term-controls">
            <span class="term-control-btn">🔍</span>
            <span class="term-control-btn">≡</span>
            <span class="term-control-btn">—</span>
            <span class="term-control-btn">□</span>
            <span class="term-control-btn close">✕</span>
        </div>
    </div>

    <div class="term-body" id="terminal">
        <div class="prompt"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> cat Cyber_Lab_Manual.txt</div>
        
        <pre style="white-space: pre-wrap; font-family: inherit; margin-top: 10px; margin-bottom: 20px;">
=== Table of Contents ===
<a href="#openssl">OpenSSL Laboratory Manual</a>
<a href="#networking">Networking Commands</a>
<a href="#ciphers">Cryptography Programs (C)</a>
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
    html_content += f'  - <a href="#{file}">{name} ({file})</a>\n'

html_content += "</pre>\n"

html_content += """<br><br><div class="prompt" id="openssl"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> cat OpenSSL_Lab_Manual.txt</div>
"""

try:
    with open(openssl_file, "r", encoding="utf-8") as f:
        openssl_text = f.read()
except:
    openssl_text = "File not found."

html_content += f"<pre style='white-space: pre-wrap; font-family: inherit; margin-top: 10px;'>\n{html.escape(openssl_text)}\n</pre>\n"

html_content += """<br><br><div class="prompt" id="networking"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> cat cmd.txt</div>
"""

try:
    with open(cmd_file, "r", encoding="utf-8") as f:
        cmd_text = f.read()
except:
    cmd_text = "File not found."

html_content += f"<pre style='white-space: pre-wrap; font-family: inherit; margin-top: 10px;'>\n{html.escape(cmd_text)}\n</pre>\n"

html_content += """<br><br><div class="prompt" id="ciphers"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> ls -l modified_ciphers/</div>
<pre style='white-space: pre-wrap; font-family: inherit; margin-top: 10px;'>
total 36
-rw-r--r-- 1 iem iem  3246 Mar 9 10:00 aes.c
-rw-r--r-- 1 iem iem  1613 Mar 9 10:00 caesar.c
-rw-r--r-- 1 iem iem  3318 Mar 9 10:00 des.c
-rw-r--r-- 1 iem iem  3436 Mar 9 10:00 double_columnar_transposition.c
-rw-r--r-- 1 iem iem  3581 Mar 9 10:00 hill.c
-rw-r--r-- 1 iem iem  2498 Mar 9 10:00 monoalphabetic.c
-rw-r--r-- 1 iem iem  4341 Mar 9 10:00 playfair.c
-rw-r--r-- 1 iem iem  2833 Mar 9 10:00 single_columnar_transposition.c
-rw-r--r-- 1 iem iem  2207 Mar 9 10:00 vigenere.c
</pre>
"""

for name, file in ciphers:
    html_content += f'<br><br><div class="prompt" id="{file}"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> cat modified_ciphers/{file}</div>\n'
    html_content += "<pre style='white-space: pre-wrap; font-family: inherit; margin-top: 10px;'>\n"
    
    path = os.path.join(ciphers_dir, file)
    if os.path.exists(path):
        with open(path, "r", encoding="utf-8") as f:
            code = f.read()
        html_content += html.escape(code)
    else:
        html_content += "File not found."
    
    html_content += "\n</pre>\n"

html_content += """
        <br><br>
        <div class="prompt"><span class="user">iem@iem-MS-7D82</span><span class="colon">:</span><span class="dir">~</span><span class="doll">$</span> <span style="display:inline-block; width:8px; height:15px; background-color:white; vertical-align: middle; animation: blink 1s step-end infinite;"></span></div>
    </div>
    
    <style>
        @keyframes blink {
            0%, 100% { opacity: 1; }
            50% { opacity: 0; }
        }
    </style>
    
    <script>
        // Update clock dynamically
        function updateClock() {
            const now = new Date();
            const months = ["Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"];
            const month = months[now.getMonth()];
            const date = now.getDate();
            let hours = now.getHours();
            let mins = now.getMinutes();
            if (hours < 10) hours = "0" + hours;
            if (mins < 10) mins = "0" + mins;
            document.getElementById('clock').innerText = month + " " + date + "  " + hours + ":" + mins;
        }
        setInterval(updateClock, 1000);
        updateClock();
    </script>
</body>
</html>
"""

with open("index.html", "w", encoding="utf-8") as f:
    f.write(html_content)

print("Generated index.html with terminal style successfully.")
