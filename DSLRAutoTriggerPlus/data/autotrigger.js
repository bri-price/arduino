var hideClass = 'd-none';
var url = "http://192.168.1.157";

function GetURL(endpoint) {
	if (url)
		return 'http://' + url + '/' + endpoint;
	return window.location.protocol + "//" + window.location.host + '/' + endpoint;
}

function isEmpty(str) {
	return (!str || 0 === str.length);
}

var settings = {
	triggerMode: 0,
	useTwoDrops: false,
	delayBeforeShooting: 1000,
	delayBeforeDrops: 100,
	dropOneSize: 95,
	delayBetweenDrops: 100,
	dropTwoSize: 95,
	delayBeforeFlash: 300,
	shootDuration: 2000,
	delayAfterLaser: 50,
	delayAfterSound: 0,
	delayAfterShooting: 100,
	ringSections: 5,
	ringLEDs: 0,
	ringBrightness: 3,
	pixelHue: 0,
	pixelSaturation: 255,
	pixelValue: 40,
	enableExternalButton: false,
	enableJoyCentreButton: true,
	joySetButtonRole: 2,
	joyResetButtonRole: 1,
	showRingWhileSetting: false

}

$('form').submit(function(){
	return false;
});

function GetSettings() {
	var url = GetURL('settings');

	$.ajax({
		type: 'GET', 
		url: url,
	}).done(function(data, _, s) {

		$.each(data, function(key, element) {

			if ($('#'+key).hasClass('x-form-check')) {
				if (element == 0) {
					$('#'+key).prop('checked', false);
				} else {
					$('#'+key).prop('checked', true);
				}
			} else {
				console.log('Setting element ' + key + ' to value ',element);
				$('#'+key).val(element);
			}
		});
		UseCheckboxValues();
		changeColor();
		if (s.status === 200) {
			ShowMessage('Got settings from controller');
		}
	});

}

function ShowMessage(message) {

	$('.alertify').html(message);
	$('.alertify').removeClass('d-none');
	setTimeout(function() { 
		$('.alertify').addClass('d-none');
	}, 1000);
}

$('#btn-cancel').click(function() {

	var data = JSON.stringify(settings)
	var url = GetURL('cancel');
	$.ajax({
		type: 'POST', 
		url: url,
		data: data
	});
});

$('#btn-shoot').click(function() {

	ReadSettings();
	var data = JSON.stringify(settings)
	var url = GetURL('shoot');
	$.ajax({
		type: 'POST', 
		url: url,
		data: data
	});
});

function ReadSettings() {
	$.each(settings, function(key, element) {

		if ($('#'+key).hasClass('x-form-check')) {
			var v = $('#'+key).is(':checked');
		} else {
			var v = $('#'+key).val();
		}
		if (v != undefined) {
			console.log(key,v);
			settings[key] = v;
		}
	});
}

$('#btn-settings').click(function() {

	ReadSettings();
	var data = JSON.stringify(settings)
	var url = GetURL('settings');

	$.ajax({
		type: 'POST', 
		url: url,
		data: data
	}).done(function(_, _, s) {
		if (s.status === 200) {
			ShowMessage('Pushed settings to controller');
		}
	});
});

$('#btn-testcam').click(function() {
	var url = GetURL('test/camera');
	$.ajax({
		type: 'POST', 
		url: url
	});
});

$('#btn-testflash').click(function() {
	var url = GetURL('test/flash');
	$.ajax({
		type: 'POST', 
		url: url
	});
});

$('#btn-testsol').click(function() {
	var url = GetURL('test/solenoid');
	$.ajax({
		type: 'POST', 
		url: url
	});
});

$('#btn-testring').click(function() {
	var url = GetURL('test/ringflash');
	$.ajax({
		type: 'POST', 
		url: url
	});
});

$('#btn-getsettings').click(function() {
	GetSettings();
});

function UseCheckboxValues() {

	setMinMax();

	var triggerMode = $('#triggerMode').val();

	if (triggerMode == 6 || triggerMode == 7 || triggerMode == 8 || triggerMode == 9) {
		$('.use-ring').removeClass(hideClass);
	} else {
		$('.use-ring').addClass(hideClass);
	}

	if (triggerMode == 6 || triggerMode == 7) {
		$('.use-ring-flash').removeClass(hideClass);
	} else {
		$('.use-ring-flash').addClass(hideClass);
	}

	if (triggerMode == 8 || triggerMode == 9) {
		$('.use-ring-sections').removeClass(hideClass);
	} else {
		$('.use-ring-sections').addClass(hideClass);
	}

	if (triggerMode == 6 || triggerMode == 8) {
		$('.use-ring-white').removeClass(hideClass);
	} else {
		$('.use-ring-white').addClass(hideClass);
	}

	if (triggerMode == 7 || triggerMode == 9) {
		$('.use-ring-hsv').removeClass(hideClass);
	} else {
		$('.use-ring-hsv').addClass(hideClass);
	}

	if (triggerMode == 1 || triggerMode == 2) {
		$('.laser').removeClass(hideClass);
		$('.sound').addClass(hideClass);
		$('.light').addClass(hideClass);
		$('.drops').addClass(hideClass);
		$('.use-flash').removeClass(hideClass);
	} else if (triggerMode == 3 || triggerMode == 4) {
		$('.sound').removeClass(hideClass);
		$('.laser').addClass(hideClass);
		$('.light').addClass(hideClass);
		$('.drops').addClass(hideClass);
		$('.use-flash').removeClass(hideClass);
	} else if (triggerMode == 5) {
		$('.light').removeClass(hideClass);
		$('.laser').addClass(hideClass);
		$('.sound').addClass(hideClass);
		$('.drops').addClass(hideClass);
		$('.use-flash').addClass(hideClass);
	} else if (triggerMode == 0) {
		$('.laser').addClass(hideClass);
		$('.sound').addClass(hideClass);
		$('.light').addClass(hideClass);
		$('.drops').removeClass(hideClass);
		checked = $('#useTwoDrops').is(':checked');
		if (checked === true) {
			$('.twodrops').removeClass(hideClass);
		} else {
			$('.twodrops').addClass(hideClass);
		}
	} else if (triggerMode == 6 || triggerMode == 7 || triggerMode == 8 || triggerMode == 9) {
		$('.laser').addClass(hideClass);
		$('.sound').addClass(hideClass);
		$('.light').addClass(hideClass);
		$('.drops').addClass(hideClass);
		$('.use-flash').addClass(hideClass);

		
		checked = $('#useTwoDrops').is(':checked');
		if (checked === true) {
			$('.twodrops').removeClass(hideClass);
		} else {
			$('.twodrops').addClass(hideClass);
		}
	}

}

function changeIPAddress() {
	url = $('#ipaddress').val();
	setCookie('url', url, 100);
}

function changeColor() {
	var hue = $('#pixelHue').val() / 255;
	var rgb = HSVtoRGB(hue, 1, 1);
	var hexCol = rgbToHex(rgb.r, rgb.g, rgb.b);
	$('#html5colorpicker').val(hexCol);

}

function clickColor() {
	
	var hexCol = $('#html5colorpicker').val();
	console.log(hexCol);

	var newRGB = hexToRgb(hexCol);
	console.log('newRGB', newRGB);

	var newHSV = RGBtoHSV(newRGB.r, newRGB.g, newRGB.b);
	console.log('newHSV', newHSV);
	var newHue = newHSV.h * 255;
	var hue = $('#pixelHue').val(newHue);
}

function componentToHex(c) {
  var hex = c.toString(16);
  return hex.length == 1 ? "0" + hex : hex;
}

function rgbToHex(r, g, b) {
  return "#" + componentToHex(r) + componentToHex(g) + componentToHex(b);
}

function hexToRgb(hex) {
  var result = /^#?([a-f\d]{2})([a-f\d]{2})([a-f\d]{2})$/i.exec(hex);
  return result ? {
    r: parseInt(result[1], 16),
    g: parseInt(result[2], 16),
    b: parseInt(result[3], 16)
  } : null;
}

function RGBtoHSV(r, g, b) {
	if (arguments.length === 1) {
			g = r.g, b = r.b, r = r.r;
	}
	var max = Math.max(r, g, b), min = Math.min(r, g, b),
			d = max - min,
			h,
			s = (max === 0 ? 0 : d / max),
			v = max / 255;

	switch (max) {
			case min: h = 0; break;
			case r: h = (g - b) + d * (g < b ? 6: 0); h /= 6 * d; break;
			case g: h = (b - r) + d * 2; h /= 6 * d; break;
			case b: h = (r - g) + d * 4; h /= 6 * d; break;
	}

	return {
			h: h,
			s: s,
			v: v
	};
}

function HSVtoRGB(h, s, v) {
	var r, g, b, i, f, p, q, t;
	if (arguments.length === 1) {
			s = h.s, v = h.v, h = h.h;
	}
	i = Math.floor(h * 6);
	f = h * 6 - i;
	p = v * (1 - s);
	q = v * (1 - f * s);
	t = v * (1 - (1 - f) * s);
	switch (i % 6) {
			case 0: r = v, g = t, b = p; break;
			case 1: r = q, g = v, b = p; break;
			case 2: r = p, g = v, b = t; break;
			case 3: r = p, g = q, b = v; break;
			case 4: r = t, g = p, b = v; break;
			case 5: r = v, g = p, b = q; break;
	}
	return {
			r: Math.round(r * 255),
			g: Math.round(g * 255),
			b: Math.round(b * 255)
	};
}

$('.x-form-select').change(function () {
	UseCheckboxValues();
});

$('.x-form-check').click(function () {
	UseCheckboxValues();
});

function setMinMax() {
	
	var ringSectionMaxs = [ 30, 20, 15, 12, 10, 6,	5,	4,	3,	2,	1 ];
	var numSectionsIndex = $('#ringSections').val();

	var max = ringSectionMaxs[numSectionsIndex];
	$('#ringLEDs').attr({"max": max});

	var currentMax = $('#ringLEDs').val();
	if (currentMax > max) {
		$('#ringLEDs').val(max);
	}
}

function getCookie(cname) {
  let name = cname + "=";
  let decodedCookie = decodeURIComponent(document.cookie);
  let ca = decodedCookie.split(';');
  for(let i = 0; i <ca.length; i++) {
    let c = ca[i];
    while (c.charAt(0) == ' ') {
      c = c.substring(1);
    }
    if (c.indexOf(name) == 0) {
      return c.substring(name.length, c.length);
    }
  }
  return "";
}

function setCookie(cname, cvalue, exdays) {
  const d = new Date();
  d.setTime(d.getTime() + (exdays*24*60*60*1000));
  let expires = "expires="+ d.toUTCString();
  document.cookie = cname + "=" + cvalue + ";" + expires + ";path=/";
}

url = getCookie('url');
console.log('cookie', url);
if (url == '') {
	url = 'localhost';
}
$('#ipaddress').val(url);

GetSettings();
UseCheckboxValues();
