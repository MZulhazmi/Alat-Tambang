const char index_html[] PROGMEM = R"rawliteral(
  <!DOCTYPE HTML><html>

  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      html {
        font-family: Times New Roman;
        display: inline-block; 
        text-align: center;
      }
        body {
          min-width: 300px;
          max-width: 1200px;
          height: 600px;
          margin: 0 auto;
        }
        h2 {
          font-family: Arial;
          font-size: 2.5rem;
          text-align: center;
        }
        img {
          display: block;
          margin-left: auto;
          margin-right: auto;
        }
        .containersensor {
          position: relative;
          text-align: center;
          color: black;
        }
        .previous {
          background-color: #f1f1f1;
          color: black;
        }
        .next {
          background-color: #04AA6D;
          color: white;
          margin-left: auto;
          margin-right: auto;
        }
        header {
          /*background-color: #ccc;*/
          padding: 10px;
          text-align: center;
          font-size: 35px;
          color: black;
          /*width: fit-content;*/
        }
        nav {
          /*background: #ccc;*/
          padding: 10px;
        }
        fieldset {
          margin: auto;
          width: 65%;
          height: 25%;
          border: 1px solid #000000;
          padding: 10px;
        }
        center {
          margin-left: auto;
          margin-right: auto;
          padding: 5px;
        }
        .box {
          margin-left: auto;
          margin-right: auto;
          width: 230px;
          padding: 10px;
          border: 3px solid gray;
          display: flex;
          align-items: flex-start;
          justify-content: space-between;
        }
        .box :first-child {
        align-self: center;
        }
        .button-1 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-1:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-1:hover {
          background-color: #77C039;
        }

        .button-1:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-1:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-1:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        .button-2 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-2:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-2:hover {
          background-color: #C03939;
        }

        .button-2:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-2:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-2:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        .button-3 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-3:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-3:hover {
          background-color: #D3CB45;
        }

        .button-3:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-3:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-2:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        
    </style>
    <title>Download Data Logger & OTA</title>
  </head>

  <body>
    <header>
      <h2>DOWNLOAD DATA LOGGER</h2>
    </header>
      <p style="text-align: center; font-size: 1.3rem;">
        Klik tombol di bawah untuk mendownload file DataLogger.csv
      </p>
      <p style="text-align: center; font-size: 1.3rem;">
        <a href="/download" download>
          <button type="button" class="button-1" role="button">Download File</button>
        </a>
      </p><br>
      <p style="text-align: center; font-size: 1.3rem;">
        Klik tombol di bawah untuk melakukan OTA
      </p>
      <p style="text-align: center; font-size: 1.3rem;">
        <a href="/ota" ota>
          <button type="button" class="button-2" role="button">Start OTA</button>
        </a>
      </p><br> 
      <p style="text-align: center; font-size: 1.3rem;">
        <a href="/Sen" class="button-4" role="button">Sensor Real Time</a>
      </p> 
    <footer><br></br>
    </footer>
  </body>
  <script>

  setInterval(function ( ) {
    var xhttp = new XMLHttpRequest();
    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        var y = (this.responseText).split(',');
        
      }
    };
    xhttp.open("GET", "/datasensor", true);
    xhttp.send();
  }, 1000) ;
  var buttonClicked = false;
  </script>
  </html>
)rawliteral";

const char index_Sen[] PROGMEM = R"rawliteral(
  <!DOCTYPE HTML><html>

  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      html {
        font-family: Times New Roman;
        display: inline-block; 
        text-align: center;
      }
        body {
          min-width: 300px;
          max-width: 1200px;
          height: 600px;
          margin: 0 auto;
        }
        h2 {
          font-family: Arial;
          font-size: 2.5rem;
          text-align: center;
        }
        img {
          display: block;
          margin-left: auto;
          margin-right: auto;
        }
        .containersensor {
          position: relative;
          text-align: center;
          color: black;
        }
        .previous {
          background-color: #f1f1f1;
          color: black;
        }
        .next {
          background-color: #04AA6D;
          color: white;
          margin-left: auto;
          margin-right: auto;
        }
        header {
          /*background-color: #ccc;*/
          padding: 10px;
          text-align: center;
          font-size: 35px;
          color: black;
          /*width: fit-content;*/
        }
        nav {
          /*background: #ccc;*/
          padding: 10px;
        }
        fieldset {
          margin: auto;
          width: 65%;
          height: 25%;
          border: 1px solid #000000;
          padding: 10px;
        }
        center {
          margin-left: auto;
          margin-right: auto;
          padding: 5px;
        }
        .box {
          margin-left: auto;
          margin-right: auto;
          width: 230px;
          padding: 10px;
          border: 3px solid gray;
          display: flex;
          align-items: flex-start;
          justify-content: space-between;
        }
        .box :first-child {
        align-self: center;
        }
        .button-1 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-1:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-1:hover {
          background-color: #77C039;
        }

        .button-1:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-1:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-1:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        .button-2 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-2:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-2:hover {
          background-color: #C03939;
        }

        .button-2:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-2:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-2:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        .button-3 {
          appearance: none;
          background-color: #9B9B9B;
          border: 1px solid rgba(27, 31, 35, .15);
          border-radius: 6px;
          box-shadow: rgba(27, 31, 35, .1) 0 1px 0;
          box-sizing: border-box;
          color: #fff;
          cursor: pointer;
          display: inline-block;
          font-family: -apple-system,system-ui,"Segoe UI",Helvetica,Arial,sans-serif,"Apple Color Emoji","Segoe UI Emoji";
          font-size: 14px;
          font-weight: 600;
          line-height: 20px;
          padding: 6px 16px;
          position: relative;
          text-align: center;
          text-decoration: none;
          user-select: none;
          -webkit-user-select: none;
          touch-action: manipulation;
          vertical-align: middle;
          white-space: nowrap;
        }

        .button-3:focus:not(:focus-visible):not(.focus-visible) {
          box-shadow: none;
          outline: none;
        }

        .button-3:hover {
          background-color: #D3CB45;
        }

        .button-3:focus {
          box-shadow: rgba(46, 164, 79, .4) 0 0 0 3px;
          outline: none;
        }

        .button-3:disabled {
          background-color: #94d3a2;
          border-color: rgba(27, 31, 35, .1);
          color: rgba(255, 255, 255, .8);
          cursor: default;
        }

        .button-2:active {
          background-color: #298e46;
          box-shadow: rgba(20, 70, 32, .2) 0 1px 0 inset;
        }
        
    </style>
    <title>Data Logger Temperature, Humidity, & Intensitas</title>
  </head>

  <body>
    <header>
      <h2>READ SENSOR REAL TIME</h2>
    </header>
    <div style="text-align: center; font-size: 1.3rem;">
      <p style="text-align: center; font-size: 1.3rem;">Real-Time Sensor</p>
      <p>Humidity = <span  id="Hum">%0%</span> %</p> 
      <p>Temperature = <span  id="TempC">%0%</span> &deg;C</p> 
      <p>Velocity = <span  id="Velo">%0%</span> m/s</p> 
      <p>Pressure = <span  id="Pres">%0%</span> Pa</p>
    </div><br>
      <p style="text-align: center; font-size: 1.3rem;">
        <a href="/" class="button-4" role="button">Home Page</a>
      </p>  
    <footer><br></br>
    </footer>
  </body>
  <script>

  setInterval(function ( ) {
    var xhttp = new XMLHttpRequest();
    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        var y = (this.responseText).split(',');
        document.getElementById("Hum").innerHTML = (y[0]);
        document.getElementById("TempC").innerHTML = (y[1]);
        document.getElementById("Velo").innerHTML = (y[2]);
        document.getElementById("Pres").innerHTML = (y[3]);
      }
    };
    xhttp.open("GET", "/datasensor", true);
    xhttp.send();
  }, 1000) ;
  var buttonClicked = false;
  </script>
  </html>
)rawliteral";

